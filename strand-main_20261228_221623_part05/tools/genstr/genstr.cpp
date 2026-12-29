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

#include <stdio.h>
#include <iostream>
#include <string>
#include <strutils.h>
#include <utils.h>
#include "cutils.h"
#include "opt.h"


struct GenStr
{
    typedef std::string string;
    typedef std::vector<string> strings;

    GenStr(std::ostream& os) : _out(os) {}

    enum Sex
    {
        sex_none,
        sex_male,
        sex_female,
    };
    
    string _prefix;
    string _charname;
    Sex _sex = sex_none;

    bool _genFaces = false;
    bool _genPerson = false;
    bool eliminateNumbers = true;
    bool _askabout = false; // gen ask template
    bool _doing = false; // gen doing template

    std::ostream& _out;
    std::ostream* _err = 0;

    string makeID(const string& s)
    {
        string s1 = replaceAll(s, ' ', 0); // drop spaces
        s1 = replaceAll(s1, '\'', 0);  // drop apostrophe
        s1 = toUpper(s1);
        return s1;
    }

#define ERR(_x) if (_err) *_err << _x << std::endl

    bool genFaces(const strings& fnames)
    {
        /* Generate strand code for character faces from picture files.
         *
         * The picture files use a naming convention like:
         * character<n>-something-something-face<n>.webp
         *
         * supply; `-prefix p` where p is the Strand code prefix for
         * the set of terms emitted.
         *
         * supply; `-char c` where c is the name of the game character.
         * used in the label of the asset resources. This might be the same
         * as `prefix` except often prefix is a shortened version.
         * without `char`, the first segment of the file name above it used
         * as the character name.
         */

        // morgan
        //  b:\tools\genstr\genstr -faces -prefix M -char m pirate3b*torso*b.webp

        // witch
        //  b:\tools\genstr\genstr -faces -prefix W -char witch witch5c*torso*a.webp

        // sultana
        //  b:\tools\genstr\genstr -faces -prefix SF -char sul sultana9*torso*b.webp

        // maddy
        //  b:\tools\genstr\genstr -faces -prefix MAD -char mad victoria81-maddy1*torso1*.webp

        // pris
        //  b:\tools\genstr\genstr -faces -prefix MAID -char maid lorna1*torso1*.webp
        // MU
        //  b:\tools\genstr\genstr -faces -prefix MU -char mu bot1e3*torso*s.webp

        // HECTOR
        //  b:\tools\genstr\genstr -faces -prefix HEC -char hec rog5evil*torso*s.webp
        // BEX
        //  b:\tools\genstr\genstr -num -faces -prefix BEX -char bex thea-*torso1as*.webp
        // Todd
        //  b:\tools\genstr\genstr -num -faces -prefix TOD -char todd nathan9*torso1as*.webp

        // Raveena
        //  b:\tools\genstr\genstr -num -faces -prefix RAV -char rav raveena*torso*.webp
    
        strings names;
        int n = fnames.size();
        names.resize(n);

        for (int i = 0; i < n; ++i)
        {
            // each name will be foo-bar-whatever1.webp
            // if one of the parts is the word "face*", then assume the
            // following specifies the name, otherwise choose the last.
            strings parts;

            string t = changeSuffix(filenameOf(fnames[i]), 0);
            split(parts, t, '-');

            int pz = parts.size();

            if (!pz)
            {
                ERR("no file name parts in " << t);
                return false;
            }

            int faceidx = -1;
            for (int i = 0; i < pz; ++i)
            {
                if (equalsIgnoreCase(stem(parts[i]), "face"))
                {
                    faceidx = i;
                    break;
                }
            }

            if (faceidx < pz-1) names[i] = toUpper(parts[faceidx + 1]);
            else names[i] = toUpper(parts[pz-1]); // fall back to last
        
            if (pz > 1 && _charname.empty())
            {
                // if `charname` not provided,
                // take first part as name of character. Drop any digit on end
                _charname = toLower(alphaOf(parts[0]));
            }

            // if not present, then default to prefix
            if (_charname.empty()) _charname = toLower(_prefix);
        }

        //for (int i = 0; i < n; ++i) cerr << fnames[i] << " -> " << names[i] << endl;

        // names might have a number on the end such as angry1 and angry2.
        // when there is just one, remove the number.
        if (eliminateNumbers)
        {
            for (int i = 0; i < n; ++i)
            {
                int cc = 1;
                string s1 = stem(names[i]);
                for (int j = 0; j<n; ++j)
                {
                    if (i == j) continue;
                    if (equalsIgnoreCase(s1, stem(names[j]))) ++cc;
                }

                if (cc == 1)
                {
                    // when there is only one common stem, then drop any number
                    //_out << "only one " << names[i] << " " << i << endl;
                    names[i] = s1;
                }
            }
        }
 

        for (int i = 0; i < n; ++i)
        {
            ERR(fnames[i] << " -> " << names[i]);
        }

        _out << "// call up\n";
        _out << _prefix << "FACES\n";
        _out << _prefix << "FACE ";
        for (int i = 0; i < n; ++i)
        {
            if (!names[i].empty())
                _out << _prefix << "FACE" << names[i] << "A ";
        }
        _out << "\n\n";

        /*
          WFACE*
          * name witchface
          * parent alley
          * aspect 1
          * pos null,0,1,1
          * alpha 0
          * z 5
          * fidgetbox 0.05,0
          */

        string facename = _charname + "face";
        strings anames;
        anames.resize(n);

        _out << "// Holding Group\n";
        _out << _prefix << "FACE*\n";
        _out << "* name " << facename << "\n";
        _out << "* parent image props resource\n";
        _out << "* aspect 1\n";
        _out << "* pos null,0,null,1\n";
        _out << "* alpha 0\n";
        _out << "* z 5\n";
        _out << "* fidgetbox 0.04,0\n";
        _out << std::endl;

        _out << "// assets\n";
        for (int i = 0; i < n; ++i)
        {
            anames[i] = _charname + "face" + toLower(names[i]);
        
            _out << _prefix << "FACE" << names[i] << "A*\n";
            _out << "* name " << anames[i] << "\n";
            _out << "* parent " << facename << "\n";
            _out << "* resource images/" << filenameOf(fnames[i]) << "\n";
            _out << "* alpha 0\n";
            _out << "* z " << std::to_string(i+1) << "\n";
            _out << std::endl;
        }

        _out << std::endl;

        _out << "// activation\n";
        for (int i = 0; i < n; ++i)
        {
            _out << _prefix << "FACE" << names[i] << "*\n";
            _out << "* name " << facename << std::endl;
            _out << "* xfade " << anames[i] << std::endl;
            _out << std::endl;
        }
        _out << std::endl;

        return true;
    }

    bool genPerson(const strings& fnames)
    {
        // generate a character.
        // expect "-char" option as name.

        if (_charname.empty())
        {
            ERR("missing name");
            return false;
        }

        // ensure name starts with capital
        _charname = CapitaliseStart(_charname);

        if (_prefix.empty()) _prefix = makeID(_charname);

        if (_askabout)
        {
            _out << _prefix << "ASKABOUT@\n";
            _out << "*- ask " << _prefix << " about PLAYER\n";
            _out << "\"I've never seen you before.\"\n";
            _out << "\n";
        }

        // object definition
        _out << _prefix << "@ ";

        string it = "it";
        if (_sex == sex_male)
        {
            it = "him";
            _out << "MAN";
        }
        else if (_sex == sex_female)
        {
            it = "her";
            _out << "WOMAN";
        }
        else
        {
            _out << "ANIMAL";
        }

        if (_askabout)
        {
            _out << " ?!" << _prefix << "BAD " << _prefix << "ASKABOUT";
        }
        _out << "\n";

        //_out << "> put " << it << " in HELL\n";
        _out << "* name\n" << _charname << "\n";
        _out << "* x it\nX" << _prefix << "\n";
        _out << "*=+?!" << _prefix << "BAD talk to " << it << "\n";
        _out << _prefix << "TALK\n";
        if (_doing)
        {
            _out << "* see " << it << "\n";
            _out << "SEE" << _prefix << "\n";
        }
        _out << "\n";

        // XCHR
        _out << "X" << _prefix << "\nIt's " << _charname << ".\n";
        _out << "\n";


        if (_doing)
        {
            _out << "SEE" << _prefix << "\n";
            _out << "[" << _prefix << "] is here, " << _prefix << "DO\n";
            _out << "\n";
        }

        // CHRDO
        if (_doing)
        {
            _out << _prefix << "DO\n";
            _out << "* looking busy.\n";
            _out << "* staring into space.\n";
            _out << "\n";
        }

        // CHRTALK
        _out << _prefix << "TALK\n";
        _out << _prefix << "TALKLOOP\n";
        _out << "\n";

        // background
        _out << _prefix << "BG1?\n";
        _out << "*- Where are you from?\n";
        _out << "\"I'm from Kerovnia.\"\n";
        _out << "\n";

        // talk loop
        _out << _prefix << "TALKLOOP? " << _prefix << "BG1";
        if (_askabout) _out << " " << _prefix << "ASKABOUT";
        _out << "\n";
        _out << "* What's the answer?\n";
        _out << "\"I've no idea.\"\n";
        _out << "*+! Done\nMAIN\n";
        _out << "\n   " << _prefix << "TALKLOOP\n";
        _out << "\n";

        // CHRINIT
        _out << _prefix << "INIT=\n";
        _out << "\\\n";
        _out << "*?!"<< _prefix << "INIT \"Hi, I'm " << _charname << ".\"\n";
        if (_doing) _out << _prefix << "PITCH\n";
        _out << "*?!" << _prefix << "BAD" << " \"Hello again.\"\n";
        if (_doing) _out << _prefix << "PITCH\n";
        _out << "\n";

        // CHARPITCH
        if (_doing)
        {
            _out << _prefix << "PITCH\n";
            _out << _charname << " starts " << _prefix << "DO\n";
            _out << "\n";
        }

        // flags
        _out << "// set this when " << _charname << " indisposed.\n";
        _out << _prefix << "BAD\n";
        _out << "\n";
        
        return true;
    }
};

using namespace std;

int main(int argc, char** argv)
{
    GenStr gs(cout);
    gs._err = &cerr;

    char** argv1 = argv+1;
    for (char**& ap = argv1; *ap; ++ap)
    {
        char* arg;
        
        // options for "person"
        if (Opt::nextOpt(ap, "-person")) gs._genPerson = true;
            
        // options for "faces"
        if (Opt::nextOpt(ap, "-faces")) gs._genFaces = true;
        if ((arg = Opt::nextOptArg(ap, "-prefix")) != 0)
            gs._prefix = toUpper(arg);
        
        if ((arg = Opt::nextOptArg(ap, "-char")) != 0)
            gs._charname = toLower(arg);

        if (Opt::nextOpt(ap, "-num")) 
        {
            // keep all numbers in file names
            gs.eliminateNumbers = false;
        }

        if ((arg = Opt::nextOptArg(ap, "-sex")) != 0)
        {
            string s = toLower(arg);
            if (s == "male" || s == "man" || s == "boy")
            {
                gs._sex = GenStr::sex_male;
            }
            else if (s == "female" || s == "woman" || s == "girl")
            {
                gs._sex = GenStr::sex_female;
            }
            else if (s == "none" || s == "animal")
            {
                gs._sex = GenStr::sex_none;
            }
            else
            {
                cerr << "-sex " << s << " not expected.\n";
            }
        }
        
        if (Opt::nextOpt(ap, "-ask")) gs._askabout = true;
        if (Opt::nextOpt(ap, "-doing")) gs._doing = true;
    }

    Opt::rebuildArgs(argc, argv);
    
    bool ok = !Opt::hasOptions(argv);

    if (!ok)
        cerr << "unrecognised option '" << *argv << "'\n";

    GenStr::strings args;

    if (ok)
    {
        for (int i = 1; i < argc; ++i) args.push_back(argv[i]);
        if (gs._genFaces) ok = gs.genFaces(args);
        else if (gs._genPerson) ok = gs.genPerson(args);
    }

    if (!ok)
    {
        fprintf(stderr, "Usage: %s [-faces [-prefix <name>] [-char name] [-num]] [-person -char name] <file1> <file2> ...\n", argv[0]);
        return -1;
    }
    
    return 0;
}
