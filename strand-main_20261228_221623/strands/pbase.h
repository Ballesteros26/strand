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

#include <string>
#include <vector>
#include "cutils.h"
#include "defs.h"
#include "utf8.h"
#include "strutils.h"
#include "mediatype.h"

#ifndef IFI_BUILD
// include features to collect source and file validation in binary
#define TOOLS_BUILD
#endif

namespace ST
{

// forward
struct Term;

struct Traits: public MediaTraits
{
    typedef std::vector<string> strings;

    static int atSimpleName(const char* p0)
    {
        // `[A-Za-z][A-Za-z0-9_]+`
        const char* p = p0;
        int l = 0;
        if (u_isalpha(*p))
        {
            ++p;
            while (u_isalnum(*p) || *p == '_' ) ++p;
            l = p - p0;
        }
        return l;
    }

    static int atName(const char* p0)
    {
        // `[A-Z][A-Z0-9-_]+`
        const char* p = p0;
        int l = 0;
        if (u_isupper(*p))
        {
            ++p;
            // hypen cannot be after first character (eg V-neck)
            while (u_isupper(*p) || u_isdigit(*p)
                   || *p == '_'
                   || (*p == '-' && (p-p0 > 1)))
                ++p;

            l = p - p0;

            // name cannot end with underscore or hypen
            if (l > 0 && (p[-1] == '_' || p[-1] == '-')) --l;
            if (l < 2) l = 0;
        }
        return l;
    }

    static string firstAlphabeticWord(const char* s)
    {
        // return first word at `s`.
        // here, a "word" is a alphanumeric term starting with a letter
        while (u_isspace(*s)) ++s;
        const char* p = s;

        // Allow an underscore to start a word as these are debug commands
        if (u_isalpha(*p) || *p == '_')
        {
            ++p;
            while (u_isalnum(*p)) ++p;
        }
        return string(s, p - s); // empty if no word
    }

    static string firstAlphabeticWord(const string& s)
    { return firstAlphabeticWord(s.c_str()); }

    /*
    static void dumpString(const char* t)
    {
        printf("#### %s\n", t);

        const unsigned char* s = (const unsigned char*)t;
        while (*s)
        {
            printf("%c(%x) ", *s, *s);
            ++s;
        }
        printf("\n");
        
        Utf8 us(t);
        uchar c;
        while ((c = us.get()) != 0)
        {
            printf("%x ", c);
        }
        printf("\n");
    }
    */

    static uint bitIndex(uint t)
    {
        uint i = 0;
        while (t) { ++i; t >>= 1; }
        return i;
    }

    static uint countBits(uint t)
    {
        // number of bits set
        uint i = 0;
        while (t)
        {
            if (t&1) ++i;
            t >>= 1;
        }
        return i;
    }

    static int skipMarkdownLink(const string& s, int at)
    {
        // moves s[at] to s[at2]
        const char* s1 = s.c_str() + at;
        const char* s2 = ::parseMarkdownLink(s1);
        return at + (s2 - s1);
    }
};

struct ParseBase: public Traits
{
    const char* posStart = 0;
    const char* pos;
    const char* lastdef = 0;
    
    string      _filename;
    int         lineno = 0;
    int         _debug = 0;
    bool        _dump = false;

    char _prevc()
    {
        return pos == posStart ? 0 : pos[-1];
    }

    void _skipc()
    {
        // skip any comments
        while (*pos == '/')
        {
            char pc = _prevc();

            // XX disallow comment after colon ':', to allow http://etc
            if (pos[1] == '/' && pc != ':')
            {
                bool atStart = !pc || pc == '\n';
                
                // "//" comment
                // skip to newline, but leave newline in stream
                // unless we started on a line, in which case ignore the
                // whole line
                while (*++pos)
                {
                    if (*pos == '\n')
                    {
                        if (atStart)
                        {
                            ++pos; // eat newline as well
                            ++lineno;
                        }
                        break;
                    }
                }
            }
            else if (pos[1] == '*')
            {
                // C comment
                ++pos; // at '*'
                while (*++pos)
                {
                    if (*pos == '\n') ++lineno;
                    else if (*pos == '*' && pos[1] == '/')
                    {
                        pos += 2;
                        break;
                    }
                }
            }
            else break;
        }
    }

    void _bump()
    {
        uint c;
        pos += Utf8::utf8toU(&c, pos);
        if (c == '\n') ++lineno;
        _skipc();
    }

#define BUMP _bump()
#define AT Utf8::_utf8toU(pos)

#define POS pos
#define GETC _getc()
#define GETCS(_s) Utf8::appendU(_s, _getc())

#define AT1 Utf8::_at1(pos)

// only use when we can advance without testing newlines
#define SETPOS(_x) POS = _x
#define SETPOSSTART(_x) posStart = _x

#define PUSHP \
    const char* _apos = pos;    \
    int _aline = lineno;
    
#define POPP \
    pos = _apos;    \
    lineno = _aline
    
#define PUSHSPAN \
    const char* _apos = pos;    
    
#define POPSPAN _popspan(_apos)

    string _popspan(const char* p)
    {
        // take string without comments from [p,pos]
        string s;
        const char* en = POS;
        PUSHP;
        SETPOS(p);
        while (POS != en) Utf8::appendU(s, _getc());
        POPP;
        return s;
    }

    uint _getc()
    {
        uint c = AT;
        BUMP;
        return c;
    }

    void _advance(const char* p)
    {
        // move one by one, so we can count lines
        while (POS != p) BUMP;
    }

    string _snippet()
    {
        string s;
        const char* p = POS;
        const char* q = p;
        if (lastdef)
        {
            if (q != lastdef && q[-1] == '\n') --q;
        
            while (q != lastdef)
            {
                --q;
                if (*q == '\n')
                {
                    ++q;
                    break;
                }
            }
        }

        if (q != p)
        {
            while (q != p) s += *q++;
            s += '^';
        }

        while (*p && *p != '\n') s += *p++;
        return s;
    }

    static void _skipws(const char** sp)
    {
        // but not newlines
        while (u_isspaceortab(**sp)) ++(*sp);
    }

    void skipws()
    {
        _skipc();
        while (u_isspaceortab(AT)) BUMP;
    }

    void skipblank()
    {
        // skip blank lines
        for (;;)
        {
            PUSHP;
            skipws();
            if (AT != '\n') { POPP; break; }
            BUMP;
        }
    }

    const char* nextNonBlank()
    {
        PUSHP;
        while (u_isspace(AT)) BUMP;
        const char* p = POS;
        POPP;
        return p;
    }



    struct PPoint
    {
        const char*     _pos;
        PPoint*         _prev = 0;
        int             _line;

        PPoint(const char* p) : _pos(p) {}
    };

    PPoint*     _pstack = 0;

    void _push()
    {
        PPoint* pp = new PPoint(POS);
        pp->_prev = _pstack;
        pp->_line = lineno;
        _pstack = pp;
    }

    void _pop()
    {
        assert(_pstack);

        PPoint* pp = _pstack;
        _pstack = pp->_prev;

        SETPOS(pp->_pos); // revert
        lineno = pp->_line;
        delete pp;
    }

    void _drop()
    {
        assert(_pstack);

        PPoint* pp = _pstack;
        _pstack = pp->_prev;
        delete pp;
    }

    void _poppush()
    {
        //_pop();
        //_push();

        assert(_pstack);
        SETPOS(_pstack->_pos);
        lineno = _pstack->_line;
    }

    bool atLiteral(const char* w) const
    {
        return startsWithIgnoreCase(POS, w);
    }

    bool parseLiteral(const char* w)
    {
        skipws();
        bool v = atLiteral(w);
        if (v) SETPOS(POS + strlen(w));
        return v;
    }

    bool _atIntegerOrFloat(int* vi, double* vd)
    {
        // if we're at a non-negative integer or float
        bool r = u_isdigit(AT);
        if (r)
        {
            // collect integer part
            *vi = AT - '0';
            for (;;)
            {
                BUMP;
                if (!u_isdigit(AT)) break;
                *vi = ((*vi)*10) + AT - '0';
            }

            *vd = 0;

            // collect fractional part
            if (AT == '.')
            {
                BUMP;
                double d = 0;
                double tens = 1;

                while (u_isdigit(AT))
                {
                    tens *= 10;
                    d += (AT - '0')/tens;
                    BUMP;
                }
                *vd = *vi + d;
            }
        }
        return r;
    }

    bool parseNumber(var& v)
    {
        int vi;
        bool r;
            
        double vd;
        r = _atIntegerOrFloat(&vi, &vd);
        if (r)
        {
            if (vd) v = var(vd); // float
            else v = var(vi); // int
        }
        return r;
    }

    static bool parseInt(const char** sp, int& v)
    {
        // parse simple integer, advance sp
        // ignore whitespace

        bool r = false;
        const char* s = *sp;
        bool neg = false;

        v = 0;
        while (u_isspace(*s)) ++s;
        if (*s == '-') { neg = true; ++s; }
        while (u_isdigit(*s))
        {
            v = v*10 + (*s++ - '0');
            r = true;
        }
        if (neg) v = -v;
        
        //LOG1("parse int ", *sp << " = " << val);
        
        if (r) *sp = s; // advance input
        return r;
    }

    static bool parseUInt(const char** sp, unsigned int& v)
    {
        int t;
        bool r = parseInt(sp, t) && t >= 0;
        v = t;
        return r;
    }

    void setup(const char* s, int line)
    {
        SETPOSSTART(s);
        SETPOS(s);
        lineno = line;
        lastdef = 0;
    }

};

#define GETENODE(_n)                    \
enode* en = (enode*)(_n)->_head;        \
assert(en && en->valid())

template<typename T> struct node
{
    typedef std::string string;
    
    uint            _type;
    T*              _head = 0;
    T*              _next = 0;

    node(int t = 0) : _type(t) {}
    node(T* l, int t) : _type(t), _head(l) {}

    virtual ~node() {}

    struct It
    {
        const T*        _n;
        It*             _up;

        It(const T* n) : _n(n), _up(0) { _down(); }

        ~It() { _purge(); }
        
        operator bool() const { return _n != 0; }
        uint type() const { return _n->_type; }

        void _down()
        {
            while (_n && _n->_head)
            {
                It* i = new It;
                i->_n = _n;
                i->_up = _up;

                _n = _n->_head;
                _up = i;
                assert(_n->valid());
            }
        }

        void _purge()
        {
            delete _up; // recursive
            _up = 0;
        }

        void _bump()
        {
            while (_n)
            {
                if (_n->_next)
                {
                    _n = _n->_next;
                    _down();
                    break;
                }
                else
                {
                    It* i = _up;
                    if (i)
                    {
                        _n = i->_n;
                        _up = i->_up;
                        i->_up = 0; // prevent stack delete
                        delete i;

                        // repeat bump
                    }
                    else
                    {
                        _n = 0; // end
                    }
                }
            }
        }

        It& operator++()
        {
            _bump();
            return *this;
        }

    private:
    
        It() {}

    };
};

    

}; // ST

