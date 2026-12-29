//
//     _____  __                           __
//    / ___/ / /_ _____ ____ _ ____   ____/ /
//    \__ \ / __// ___// __ `// __ \ / __  / 
//   ___/ // /_ / /   / /_/ // / / // /_/ /  
//  /____/ \__//_/    \__,_//_/ /_/ \__,_/   
//                                           
//  Copyright (©) Strand Games 2024.
//
//  This program is free software: you can redistribute it and/or modify it
//  under the terms of the GNU Lesser General Public License (LGPL) as published
//  by the Free Software Foundation, either version 3 of the License, or (at
//  your option) any later version.
// 
//  This program is distributed in the hope that it will be useful, but WITHOUT
//  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
//  FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License
//  for more details.
// 
//  You should have received a copy of the GNU Lesser General Public License
//  along with this program. If not, see <http://www.gnu.org/licenses/>.
// 
// 
//  info@strandgames.com
//

#ifdef USEMPG

#include <assert.h>
#include "logged.h"
#include "types.h"
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_imgui.h"
#include "fetcher.h"
#include "mpeg.glsl.h"
#include "sokstate.h"

#define PL_MPEG_IMPLEMENTATION
#define PLM_NO_STDIO
#include "pl_mpeg.h"

extern Fetcher fetcher;
extern SOKState state;

#define AUDIO_VIDEO_CHANNEL 10

#include "imtexloader.h"
#include "imaudio.h"

extern ImTexLoader* texLoader;
extern AudioState audioState;

void VideoState::Stream::initDecoder()
{
    assert(!_plm);

    _plm_buffer = plm_buffer_create_with_capacity(mpegBufSize);
    plm_buffer_set_load_callback(_plm_buffer, &_plmpeg_load_callback, this);

    // buffer will be destroyed with plm
    _plm = plm_create_with_buffer(_plm_buffer, true);
    assert(_plm);
    
    plm_set_video_decode_callback(_plm, &_video_cb, this);
    plm_set_audio_decode_callback(_plm, &_audio_cb, this);

    // do not set video system to loop, do it ourselves
    plm_set_loop(_plm, false);
    
    plm_set_audio_enabled(_plm, 1); // TRUE

    //LOG1("mpeg init decoder, audio streams ", na);
    setDecoderLeadTime(0);

    // interval between starting the decoder and the first video callback
    _waitingForFrame = true;
}

void VideoState::Stream::plmpeg_load_callback(plm_buffer_t* self)
{
    assert(self->discard_read_bytes);
    plm_buffer_discard_read_bytes(self);
            
    int wanted = self->capacity - self->length;
    if (!wanted) return;

    //LOG1("mpeg load callback ", _vi << " " << wanted);
    
    int a = 0;
    
    while (_dbuf && wanted > 0)
    {
        a = _dbuf->_size - _dpos;

        Buf* nb = _dbuf->_next;

        if (_vi._oneshot && !a)
        {
            _data = nb;  // can be null
            _size -= _dbuf->_size;
            LOG2("stream deleting buf ", _vi << " " <<_dbuf->_size);
            delete _dbuf;
            _dbuf = nb;

            // reset last
            if (!_dbuf) _dlast = &_data;
        }
        
        if (!a && nb)
        {
            _dbuf = nb;
            _dpos = 0;
            a = _dbuf->_size;
        }

        if (!a && _loaded && _vi._loop)
        {
            // at end of data, start over for loop
            assert(_data);
            _dbuf = _data;
            _dpos = 0;
            a = _dbuf->_size;            
            LOG2("stream data loop ", _vi);
        }

        if (!a) break;
                
        int r = u_min(wanted, a);

        //LOG1("mpeg load callback fed ", r << " leaving:" << _size);
                    
        uint8_t* dst = self->bytes + self->length;
        memcpy(dst, _dbuf->_data + _dpos, r);
        self->length += r;

        _dpos += r;
        wanted -= r;
    }

    if (wanted > 0)
    {
        LOG4("mpeg load callback did not fill buffer ", _vi << " " << -wanted);
    }
}

void VideoState::Stream::setDecoderLeadTime(float dt)
{
    double lt = audioState.audioLeadTime();
    lt += dt;
    LOG3("MPEG decoder lead time ", lt);
    plm_set_audio_lead_time(_plm, lt);
}

void VideoState::Stream::pollDecode()
{
    if (_plm)
    {
        if (!_ended && plm_has_ended(_plm))
        {
            if (!_loaded)
            {
                // we can't have ended if we havent finished loading
                // we have stalled.
                markStalled();
                
                // XX reset this
                _plm->has_ended = false;
            }
            else
            {
                if (_vi._loop)
                {
                    LOG2("stream playback loop ", _vi);
                    rewind();
                }
                else
                {
                    markEnd();
                    LOG2("stream playback ended ", _vi);
                }
            }
        }

        if (!_ended)
        {
            //LOG1("polling stream ", _vi);

#if 0  // XX TODO: breaks decode ???           
            if (!_vi._gotHeader)
            {
                _vi._gotHeader = plm_has_headers(_plm);
                
                if (_vi._gotHeader)
                {
                    _vi._videoCount = plm_get_num_video_streams(_plm);
                    _vi._audioCount = plm_get_num_audio_streams(_plm);
                    _vi._vw = plm_get_width(_plm);
                    _vi._vh = plm_get_height(_plm);
                    _vi._frameRate = plm_get_framerate(_plm);
                    _vi._sampleRate = plm_get_samplerate(_plm);
                    _vi._duration = plm_get_duration(_plm);

                    plm_rewind(_plm);
                                    
                    LOG2("got headers ", _vi);
                }
                else
                {
                    //LOG1("waiting for mpg headers ", _vi);
                }
            }
#endif            
            pollDecodeStep();

        }
    }
}

void VideoState::Stream::pollDecodeStep()
{
    double ft = sapp_frame_duration();
    double now = _host->_timeNow;
    double t;
    double dt;

    t = now + ft;

    if (_lastPollTime)
    {
        dt = t - _lastPollTime;
    }
    else
    {
        dt = ft;
    }
    _lastPollTime = t;
    
    //LOG1("poll decode ", dt << " now " << now);
    
    plm_decode(_plm, dt);
}

void VideoState::Stream::updateTexture(int idx, plm_plane_t* plane)
{
    int w = plane->width;
    int h = plane->height;

    assert(_vi._tex);
    ImTex& tex = *_vi._tex;

    //LOG1("stream update texture ", tex._name << " " << idx);

    sg_image sgi;
    
    if (!idx)
    {
        if (tex._tid)
        {
            sgi.id = FROMTEXID(tex._tid);
        }
        else
        {
            tex.setDimensions(w, h, 1);

            // we will be inside imtexloader already waiting for tex
            texLoader->_trimPool(tex);

            sgi = tex.makeImage(0); // no data!
            if (sgi.id)
            {
                tex._tid = TOTEXID(sgi.id);
            }
        }
    }
    else
    {
        if (tex._tidvid[idx-1])
        {
            sgi.id = FROMTEXID(tex._tidvid[idx-1]);
        }
        else
        {
            ImTex t1;
            t1.setDimensions(w, h, 1);
            texLoader->_trimPool(t1);
            sgi = t1.makeImage(0); // no data!
            if (sgi.id)
            {
                tex._tidvid[idx-1] = TOTEXID(sgi.id);
            }
        }
    }

    if (sgi.id)
    {
        sg_image_data d2 = {};
        d2.subimage[0][0] = {
            .ptr = plane->data,
            .size = (size_t)(w * h)
        };
            
        sg_update_image(sgi, &d2);
    }
}

void VideoState::Stream::video_cb(plm_t* mpeg, plm_frame_t* frame)
{
    //LOG4("mpeg video callback ", frame->time << " " << frame->width << "x" << frame->height);

    _waitingForFrame = false;

    if (_lastRenderCount != _host->_renderCount)
    {
        _lastRenderCount = _host->_renderCount;
    
        updateTexture(0, &frame->y);
        updateTexture(1, &frame->cb);
        updateTexture(2, &frame->cr);
        
        assert(_vi._tex->isVideo());
    }
    else
    {
        //LOG1("video prevented multiple images ", _lastRenderCount);
    }
}

void VideoState::Stream::audio_cb(plm_t* mpeg, plm_samples_t* frame)
{
    assert(_plm);
    
    uint c = frame->count;
    if (c > 0)
    {
        //LOG1("mpeg audio callback ", name() << " " << frame->time << " count:" << c);

        uint chans = 2; // XX is this always true?
        AudioState::Track* tr;

        // this callback means we have audio
        _hasAudio = true;

        {
            AUDIO_LOCK(audioState);
            tr = audioState.findTrack(name());

            if (!tr)
            {
                AudioInfo ai;
                ai._name = name();
                ai._chan = AUDIO_VIDEO_CHANNEL;
                //ai._vol = _vi._audioVol;

                tr = audioState.addTrack(ai);
                tr->_state = AudioState::tr_loading;
                tr->setLevel(_vi._audioVol);
                
                // treat as a preload, which stops it being thrown out.
                tr->_preload = true;

            }
        }

        if (chans == 2)
        {
            tr->addStereoInterleaved(c, frame->interleaved);
        }
        else
        {
            assert(chans == 1);
            tr->addMono(c, frame->interleaved);
        }

        //LOG1("video audio buffer now ", audioState.bufferTime(tr));
    }
}

void VideoState::Stream::audioReady()
{
    AudioState::Track* tr = audioState.findTrack(name());
    if (!tr)
    {
        LOG3("audioReady, no track ", name());
        return;
    }

#ifdef LOGGING
    float bt = audioState.bufferTime(tr);

    if (_aStart)
    {
        float dt = _host->_timeNow - _aStart;
        if (dt > bt)
        {
            LOG2("video audio buffer too low ", bt << " < " << dt);
        }
        else
        {
            //LOG1("video audio buffer spare ", bt-dt);
        }
    }
#endif        

    double st = _vi._startTime;
    bool waiting = st && _host->_timeNow < st;
            
    if (!waiting)
    {
        if (!audioState._trackPlaying(tr))
        {
            bool p = audioState._playTrack(tr, 0) != 0;
            if (p) markAStart();
        }
    }
    else
    {
        LOG4("video audio waiting to start ", _host->_timeNow << " < " << st);
    }
}

void VideoState::Stream::_purgeDecoder()
{
    if (_plm)
    {
        audioState.stopChannel(AUDIO_VIDEO_CHANNEL);
        plm_destroy(_plm);
        _plm = 0;
        _plm_buffer = 0; // destroyed by plm
    }
}

void VideoState::Stream::rewind()
{
    if (_plm)
    {
        LOG1("video rewind ", _vi._name);

        audioState.stopChannel(AUDIO_VIDEO_CHANNEL);        
        plm_rewind(_plm);
        resetPos();

        // we have already textures, but the old picture
        // wait until new frames come out the decoder.
        markEnd();  // reset
        _ended = false;
    }
}

#endif // USEMPG
