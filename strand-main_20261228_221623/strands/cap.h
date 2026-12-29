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

#include "utf8.h"
#include "logged.h"

#define TAG_CAP "Cap, "

namespace ST
{

struct Capture
{
    typedef std::string string;
    
    struct Elt
    {
        // element is either a term a value or a string.
        // when neither term or v are valid, then string is valid.
        Term*       _term = 0;
        var         _v;
        string      _s;

        Elt() {}
        Elt(Term* t) : _term(t) {}
        Elt(const var& v) : _v(v.copy()) {}
        Elt(const string& s) : _s(s) {}
        Elt(const Elt& e)
        {
            // copy constructor needs to copy v
            _term = e._term;
            _v = e._v.copy();
            _s = e._s;
        }

        bool operator==(const Elt& e) const
        {
            bool r = false;
            
            if (_term)
            {
                // must be a term match, no stringification
                r = (_term == e._term);
            }
            else if (_v)
            {
                if (e._v) r = (_v == e._v);
                else
                {
                    // allow stringification of values to match
                    // null string never matches anything
                    if (e._s.size())
                    {
                        r = equalsIgnoreCase(_v.toString(), e._s);
                    }
                }
            }
            else
            {
                assert(_s.size());  // null elt?

                // allow stringification of values to match
                if (e._v)
                {
                    r = equalsIgnoreCase(_s, e._v.toString());
                }
                else
                {
                    r = equalsIgnoreCase(_s, e._s);
                }
            }

            //LOG1(TAG_CAP "compare ", toStringTyped() << " == " << e.toStringTyped() << ", result: " << r);

            return r;
        }

        string toStringTyped() const
        {
            string s;
            if (_term) s = "Term";
            else if (_v) s = "var";
            else s = "string";
            s += ':';
            s += toString();
            return s;
        }
        
        string toString(var::Format* f = 0) const
        {
            string s;
            if (_term) s = _term->_name;
            else if (_v) s = _v.toString(f);
            else s = _s;
            return s;
        }

        friend std::ostream& operator<<(std::ostream& os, const Elt& e)
        { return os << e.toString(); }

        var toVar() const
        {
            // will be a string unless the elt holds a var.
            if (_term) return _term->_name;
            else if (_v) return _v.copy();
            return _s;
        }

        void fromVar(const var& v)
        {
            // only unpack into a blank Elt
            assert(!_term && !_v && _s.empty());

            if (v)
            {
                const char* s = v.rawString();
                if (s)
                {
                    _term = Term::find(s);
                    if (!_term)
                    {
                        // is just a string!
                        _s = s;
                    }
                }
                else
                {
                    // is a val
                    _v = v.copy();
                    
                }
            }
        }
    };

    typedef std::list<Elt>  Elts;

    Elts            _elts;
    bool            _autolink = false;

    bool empty() const { return _elts.empty(); }
    int size() const { return _elts.size(); }
    void clear()
    {
        _elts.clear();
    }
    
    operator bool() const { return !empty(); }

    void add(Term* t) { if (t) _elts.emplace_back(Elt(t)); }
    void add(const var& v)  { if (v) _elts.emplace_back(Elt(v)); }
    void add(const string& s)
    {
        if (!s.empty())
        {
            if (!empty())
            {
                Elt& e = _elts.back();
                if (!e._s.empty())
                {
                    concatStrings(e._s, s);
                    return;
                }
            }

            // otherwise append a new string
            _elts.emplace_back(Elt(s));
        }
    }

    void add(const char* s)
    {
        if (s && *s) add(string(s));
    }

    void add(char c)
    {
        if (!empty())
        {
            Elt& e = _elts.back();
            if (!e._s.empty())
            {
                // append to existing string
                e._s += c;
                return;
            }
        }

        string s;
        s += c;
        _elts.emplace_back(Elt(s));

    }

    void add(const Elt& e)
    {
        // use copy constructor to dup var if present
        _elts.push_back(e);
    }

    bool contains(const Elt& e)
    {
        for (auto& ei : _elts)
            if (ei == e) return true;
        return false;
    }

    bool match(const Elt& e) { return contains(e); }

    bool matchSimple(const char* s) const
    {
        // are we just one string?
        bool v = false;
        if (s && *s)
        {
            if (size() == 1) // insist we are just one string
            {
                const Elt& e = _elts.front();
                v = (e._s == s);
            }
        }
        return v;
    }

    var toVar() const
    {
        var v;
        int sz = size();
        if (sz == 1) v = _elts.front().toVar();
        else if (sz > 1)
        {
            // make into a list.
            for (auto& e : _elts) v.append(e.toVar());
        }
        return v;
    }

    void fromVar(const var& v)
    {
        assert(_elts.empty());
        if (v)
        {
            if (v.isList())
            {
                int sz = v.size();
                for (int i = 0; i < sz; ++i)
                {
                    Elt e;
                    e.fromVar(v[i]);
                    _elts.push_back(e);
                }
            }
            else
            {
                Elt e;
                e.fromVar(v);
                _elts.push_back(e);
            }
        }
    }

    string toString() const
    {
        // dump the cap
        string s;
        for (auto& e : _elts)
        {
            if (!s.empty()) s += ", ";
            s += e.toString();
        }
        return s;
    }

    friend std::ostream& operator<<(std::ostream& os, const Capture& c)
    { return os << c.toString(); }

};

}; // ST
