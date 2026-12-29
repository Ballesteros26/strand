//
//     _____  __                           __
//    / ___/ / /_ _____ ____ _ ____   ____/ /
//    \__ \ / __// ___// __ `// __ \ / __  / 
//   ___/ // /_ / /   / /_/ // / / // /_/ /  
//  /____/ \__//_/    \__,_//_/ /_/ \__,_/   
//                                           
//  Copyright (©) Strand Games 2025.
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

#pragma once

struct AudioDecodeState
{
    typedef std::string string;
    
    // this data is not owned by this state
    unsigned char* _data = 0;
    int _dsize = 0;

    string _name;
    AudioState::Track* _track = 0;
    
    stb_vorbis* _vorb = 0;

    bool _started = false;
    bool _failed = false;

    int  _vused = 0;
    int  _verror = 0;
    int  _totalSamples = 0;
    int  _channels = 0;
    int  _sampleRate = 0;

    static const int abufz = 16*1024; // samples
    float sbufL[abufz];
    float sbufR[abufz];

    AudioDecodeState(const string& name, AudioState::Track* t)
        : _name(name), _track(t) {}

    ~AudioDecodeState() { _purge(); }

    void setData(const unsigned char* d, int sz)
    {
        assert(d && sz);
            
        _data = (unsigned char*)d;
        _dsize = sz;
    }
    
    bool decodeStep()
    {
        // return true if more to do
        bool r = !_failed;

        if (r)
        {
            r = _decodeStep();
        }

        return r;
    }

    bool _decodeStep()
    {
        // return true if more to do
        bool res = false;
        
        assert(!_failed);
        
        if (!_started && _dsize > 0)
        {
            assert(!_vorb);
            _vorb = stb_vorbis_open_pushdata(_data,
                                             _dsize,
                                             &_vused,
                                             &_verror,
                                             0);

            if (_vorb)
            {
                stb_vorbis_info vi = stb_vorbis_get_info(_vorb);
                _channels = vi.channels;
                _sampleRate = vi.sample_rate;
                LOG2("decode audio ", _name << " nchan:" << _channels << " sample rate:" << _sampleRate);

                _started = true;

                if (_channels < 1 || _channels > 2)
                {
                    LOG2("audio output channels not supported ", _channels);
                    _failed = true;
                    
                    _purge();  // drop vorb
                }
            }
            else
            {
                if (_verror != VORBIS_need_more_data) _failed = true;
            }
        }

        // collect a bunch of output at a time rather than emitting
        // each frame as a new packet

        int sused = 0;
        float** out;
        int samples = 0;
        
        if (_vorb) for (;;) 
        {
            int channels;
            
            samples = 0;

            int r = _dsize - _vused;
            if (r <= 0) break;

            int u = stb_vorbis_decode_frame_pushdata(_vorb,
                                                     _data + _vused,
                                                     r,
                                                     &channels,
                                                     &out,
                                                     &samples);

            //LOG1("audiodecode ", _name << " r=" << r << " u=" << u << " samples=" << samples);

            // more to do unless no progress and no samples
            res = (u || samples);

            if (!res) break;

            // should not change through decoding
            assert(!samples || channels == _channels);

            _vused += u;

            if (sused + samples > abufz)
            {
                // exceeded buffer, commit what we have
                break;
            }

            if (samples > 0)
            {
                // channels is 1 or 2
                memcpy(sbufL + sused, out[0], samples*sizeof(float));
                if (channels == 2)
                {
                    memcpy(sbufR + sused, out[1], samples*sizeof(float));
                }                    
                sused += samples;
            }
        }

        if (sused)
        {
            assert(_track);

            //LOG1("decoded audio chunk of samples, ", sused);

            if (_channels == 1) _track->addMono(sused, sbufL);
            else
            {
                // channels == 2
                _track->addStereo(sused, sbufL, sbufR);
            }
            _totalSamples += sused;
        }

        // what about the last batch of samples?
        if (samples > 0)
        {
            //LOG1("decoded audio extra samples, ", samples);
            if (_channels == 1) _track->addMono(samples, out[0]);
            else
            {
                // channels == 2
                _track->addStereo(samples, out[0], out[1]);
            }
            _totalSamples += sused;                
        }
        
        return res;
    }

    void _purge()
    {
        if (_vorb)
        {
            stb_vorbis_close(_vorb);
            _vorb = 0;
        }
    }
};
