//
//     _____  __                           __
//    / ___/ / /_ _____ ____ _ ____   ____/ /
//    \__ \ / __// ___// __ `// __ \ / __  / 
//   ___/ // /_ / /   / /_/ // / / // /_/ /  
//  /____/ \__//_/    \__,_//_/ /_/ \__,_/   
//                                           
//  Copyright (©) Strand Games 2023.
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

#include <stdio.h>
#include <string.h>

/// very simple string buffer
struct SBuf 
{
    // most are small, but use bigger growsize when not enough
    static const int initSize = 256;
    static const int growSize = 8192;  // must be power of 2

    enum Mode
    {
        mode_normal = 0,
        mode_noquotes = 1,
    };

    // Constructors
    SBuf()
    {
        _init();
        _grow(initSize); 
        _buf[_pos] = 0;
    }

    // Destructor
    ~SBuf() { _purge(); }

    // NB: can return null
    operator const      char*() const { return _buf; }
    operator char*() { return _buf; }
    
    unsigned int        size() const { return _pos; }
    char                last() const { return _pos ? _buf[_pos-1] : 0; }
    bool                truncated() const { return _truncated; }

    bool        modeNoQuotes() const { return (_mode & mode_noquotes) != 0; }

    void reset() { _pos = 0; }
    void setMaxSize(unsigned int n) { _maxSpace = n; }

    void add(char c)
    {
        if (_spaceFor(2)) // space for terminator
        {
            _buf[_pos++] = c;
            _buf[_pos] = 0;
        }
    }

    void insert(char c, unsigned int at)
    {
        if (at >= _pos) add(c);
        else if (_spaceFor(1))
        {
            // include existing terminator
            memmove(_buf + at + 1, _buf + at, _pos - at + 1);
            
            _buf[at] = c;
        }
    }

    void add(const char* s)
    {
        // will terminate
        write(s, strlen(s));
    }

    void addLongString(long v)
    {
        char buf[64];
        sprintf(buf, "%ld", v);
        add(buf);
    }

    void addFloatString(float f)
    {
        char buf[32];
        sprintf(buf, "%f", f);
        add(buf);
    }

    unsigned char readByte()
    {
        unsigned char c = 0;
        if (_pos < _space)
            c = (unsigned char)_buf[_pos++];
        return c;
    }

    unsigned int readShort()
    {
        // write LSB, MSB

        unsigned short v;
        read(&v, 2); // XXX ENDIAN!
        return v;
    }

    unsigned int readInt32()
    {
        unsigned int v;
        read(&v, 4); // XXX ENDIAN!
        return v;
    }

    void writeShort(unsigned short v)
    {
        // write LSB, MSB
        
        // XXX ENDIAN!
        write(&v, 2);
    }

    void writeInt32(unsigned int v)
    {
        // XXX ENDIAN!
        write(&v, 4);
    }

    void write(const void* p, unsigned int n)
    {
        if (!_spaceFor(n+1))
        {
            // copy what we can
            n = _space - _pos - 1;
        }

        memcpy(_buf + _pos, p, n);
        _pos += n;

        // maintain terminator
        _buf[_pos] = 0;
    }

    void read(void* p, unsigned int n)
    {
        unsigned int r = _space - _pos;
        if (n <= r)
        {
            memcpy(p, _buf + _pos, n);
            _pos += n;
        }
        else memset(p, 0, n);
    }

    void clear()
    {
        _purge();
        _grow(initSize);
        _buf[_pos] = 0;
    }

    char* donate()
    {
        char* p = _buf;
        _init();
        return p;
    }

private:

    void _purge()
    {
        delete [] _buf;
        _init();
    }

    void _init()
    {
        _buf = 0;
        _space = 0;
        _pos = 0;
        _maxSpace = 0;  // unlimited
        _truncated = false;
        _mode = 0;
    }

    bool _spaceFor(unsigned int n)
    {
        unsigned int r = _space - _pos;
        bool ok = r >= n;
        if (!ok)
        {
            unsigned int g = n - r;

            // round up to a whole number of growsizes
            g = (g + (growSize - 1)) & ~(growSize - 1);
            
            _grow(g);

            ok = _space - _pos >= n;
            if (!ok) _truncated = true;
        }
        return ok;
    }

    void _grow(unsigned int n)
    {
        // grow by `n'
        char* p;
        unsigned int sz;

        sz = _space + n;

        // clamp to max, if defined
        if (_maxSpace && sz > _maxSpace)
            sz = _maxSpace;

        if (sz > _space)
        {
            p = new char[sz];

            if (_buf)
            {
                memcpy(p, _buf, _pos + 1);
                delete [] _buf;
            }
        
            _buf = p;
            _space = sz;
        }
    }

    char*               _buf;
    unsigned int        _space;
    unsigned int        _pos;

    // optional limit on size. 0 => unlimited
    unsigned int        _maxSpace;

    // if max space was hit and content truncated.
    bool                _truncated;

public:
    
    bool                _mode;
};

