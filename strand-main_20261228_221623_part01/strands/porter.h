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
#include "strutils.h"

#if defined(__cplusplus) && !defined(__OBJC__)
extern "C"
{
#endif
    int stem(char * p, int i, int j);
#if defined(__cplusplus) && !defined(__OBJC__)
};
#endif


static inline std::string wordStem(const char* s)
{
    int l = strlen(s);
    if (l > 1)
    {
        char* b = new char[l + 1];
        memcpy(b, s, l + 1);
        l = stem(b, 0, l-1);
        std::string ss(b, l+1);
        delete [] b;
        return ss;
    }
    return s;
}

static inline std::string wordStem(const std::string& s)
{
    return wordStem(s.c_str());
}


