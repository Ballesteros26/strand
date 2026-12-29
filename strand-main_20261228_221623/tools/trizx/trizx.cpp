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
#include "cutils.h"
#include "strutils.h"
#include "utils.h"
#include <vector>
#include <assert.h>

#include "fd.h"
#include "html.h"
#include "graph.h"

#define TRIZ_TRIZ       "trizbort"
#define TRIZ_MAP        "map"
#define TRIZ_ROOM       "room"
#define TRIZ_ID         "id"
#define TRIZ_NAME       "name"
#define TRIZ_LINE       "line"
#define TRIZ_DOCK       "dock"
#define TRIZ_PORT       "port"
#define TRIZ_DESC       "description"
#define TRIZ_STARTTEXT  "startText"
#define TRIZ_ENDTEXT    "endText"
#define TRIZ_ISDARK     "isDark"
#define TRIZ_LOCKED     "locked"  // doors
#define TRIZ_LOCKABLE   "lockable"  // doors
#define TRIZ_ONEWAY     "oneWay"
#define TRIZ_FLOW       "flow"
#define TRIZ_SUBTITLE   "subtitle"
#define TRIZ_STYLE      "style"
#define TRIZ_DASHED     "dashed"
#define TRIZ_ENDROOM    "isEndRoom"

struct Trizx
{
    typedef std::string string;
    typedef std::vector<string> Strings;
    typedef Graph<int>  Map;
    
    struct Room: public Map::Node
    {
        typedef Map::Node parentT;
        string     _name;
        string     _desc;
        string     _label; // subtitle
        string     _userID;  // for emitters
        bool       _inside = false;

        // as marked by triz. we use this to describe as "in".
        bool           _endroom = false;

        Room(int id, const string& name) : parentT(id), _name(name) {}

        friend std::ostream& operator<<(std::ostream& os, const Room& r)
        { return os << r._name << ":" << r._id; }
    };

    enum Direction
    {
        dir_void = 0,
        dir_n,
        dir_nne,
        dir_ne,
        dir_ene,
        dir_e,
        dir_ese,
        dir_se,
        dir_sse,
        dir_s,
        dir_ssw,
        dir_sw,
        dir_wsw,
        dir_w,
        dir_wnw,
        dir_nw,
        dir_nnw,
        dir_up,
        dir_down,
        dir_in,
        dir_out,
        dir_max,
    };

    static Direction parseDirection(const string& ds, bool error = true)
    {
        return parseDirection(ds.c_str(), error);
    }
    
    static Direction parseDirection(const char* ds, bool error = true)
    {
        if (equalsIgnoreCase(ds, "n")) return dir_n;
        else if (equalsIgnoreCase(ds, "e")) return dir_e;
        else if (equalsIgnoreCase(ds, "s")) return dir_s;
        else if (equalsIgnoreCase(ds, "w")) return dir_w;
        
        else if (equalsIgnoreCase(ds, "ne")) return dir_ne;
        else if (equalsIgnoreCase(ds, "se")) return dir_se;
        else if (equalsIgnoreCase(ds, "sw")) return dir_sw;
        else if (equalsIgnoreCase(ds, "nw")) return dir_nw;

        else if (equalsIgnoreCase(ds, "nne")) return dir_nne;
        else if (equalsIgnoreCase(ds, "ene")) return dir_ene;
        else if (equalsIgnoreCase(ds, "ese")) return dir_ese;
        else if (equalsIgnoreCase(ds, "sse")) return dir_sse;

        else if (equalsIgnoreCase(ds, "ssw")) return dir_ssw;
        else if (equalsIgnoreCase(ds, "wsw")) return dir_wsw;
        else if (equalsIgnoreCase(ds, "wnw")) return dir_wnw;
        else if (equalsIgnoreCase(ds, "nnw")) return dir_nnw;
        
        else if (equalsIgnoreCase(ds, "in")) return dir_in;
        else if (equalsIgnoreCase(ds, "out")) return dir_out;
        else if (equalsIgnoreCase(ds, "up")) return dir_up;
        else if (equalsIgnoreCase(ds, "down")) return dir_down;
        else
        {
            if (error)
            {
                LOG1("bad direction ", ds);
            }
        }
        return dir_void;
    }

    static const char* directionName(Direction d)
    {
        if (d < dir_max)
        {
            static const char* dirTab[] =
                {
                    "void",
                    "n",
                    "nne",
                    "ne",
                    "ene",
                    "e",
                    "ese",
                    "se",
                    "sse",
                    "s",
                    "ssw",
                    "sw",
                    "swe",
                    "w",
                    "wnw",
                    "nw",
                    "nnw",
                    "up",
                    "down",
                    "in",
                    "out",
                };

            return dirTab[d];
        }
        return "unknown";
    }

    struct Exit: public Map::Connection
    {
        typedef Map::Connection parentT;
        
        Direction      _d;

        bool           _conditional = false;
        bool           _oneshot = false;

        // do not generate choices for destinations
        bool           _quiet = false;

        // "name" in the triz maps to a direction label
        string         _label;

        Exit(Room* r1, Room* r2, Direction d) : parentT(r1, r2), _d(d) {}

        Room* from() const { return (Room*)_from; }
        Room* to() const { return (Room*)_to; }
        
        friend std::ostream& operator<<(std::ostream& os, const Exit& e)
        {
            os << e.from()->_name << " " << directionName(e._d) << " to " << e.to()->_name;
            if (!e._label.empty()) os << " # " << e._label;
            return os;
        }
    };

    typedef HNode::Nodes Nodes;
    
    NodeParser          _np;
    Map                 _map;

    Room* findRoom(int id) { return (Room*)_map.findNode(id); }

    string getStringAttr(NodeTag* n, const char* tag)
    {
        string s = n->getAttr(tag).toString();

        // take out any DOS newlines embedded
        return replaceAll(s, "\r", "");
    }

    void internMapRooms(NodeTag* root)
    {
        for (Nodes::iterator it = root->_content.begin();
             it != root->_content.end(); ++it)
        {
            HNode* n = it;
            if (n->type() == HNode::nodeTypeTag)
            {
                NodeTag* nt = (NodeTag*)n;
                if (equalsIgnoreCase(nt->_tag, TRIZ_ROOM))
                {
                    int id = nt->getAttr(TRIZ_ID).toInt();
                    string name = getStringAttr(nt, TRIZ_NAME);
                    string desc = getStringAttr(nt, TRIZ_DESC);
                    string subtitle = getStringAttr(nt, TRIZ_SUBTITLE);
                    bool inside = getStringAttr(nt, TRIZ_ISDARK) == "yes";
                    bool endroom = getStringAttr(nt, TRIZ_ENDROOM) == "yes";
                    
                    bool ok = id > 0 && !name.empty();
                    
                    if (ok)
                    {
                        ok = !findRoom(id);

                        if (!ok)
                        {
                            LOG1("duplicate room id", id);
                        }

                        if (ok)
                        {
                            Room* r = new Room(id, name);
                            r->_desc = desc;
                            r->_inside = inside;
                            r->_endroom = endroom;
                            r->_label = subtitle;
                            LOG3("adding room ", *r);
                            _map.add(r);
                        }
                    }

                    if (!ok)
                    {
                        LOG3("Bad room node ", nt->toString());
                    }
                }
                else if (equalsIgnoreCase(nt->_tag, TRIZ_LINE))
                {
                    // connections
                    // deal with these in second pass
                }
                else
                {
                    LOG3("skipping node ", nt->_tag);
                }
            }
        }
    }

    void internMapConnections(NodeTag* root)
    {
        for (Nodes::iterator it = root->_content.begin();
             it != root->_content.end(); ++it)
        {
            HNode* n = it;
            if (n->type() == HNode::nodeTypeTag)
            {
                NodeTag* nt = (NodeTag*)n;
                if (equalsIgnoreCase(nt->_tag, TRIZ_ROOM))
                {
                    // dealt with in first pass.
                }
                else if (equalsIgnoreCase(nt->_tag, TRIZ_LINE))
                {
                    // connections

                    var ids[2];
                    var ports[2];
                    int cc = 0;

                    for (Nodes::iterator it = nt->_content.begin();
                         it != nt->_content.end(); ++it)
                    {
                        HNode* n = it;
                        if (n->type() == HNode::nodeTypeTag)
                        {
                            NodeTag* cn = (NodeTag*)n;
                            if (equalsIgnoreCase(cn->_tag, TRIZ_DOCK))
                            {
                                if (cc < 2)
                                {
                                    ids[cc] = cn->getAttr(TRIZ_ID);
                                    ports[cc] = cn->getAttr(TRIZ_PORT);
                                }
                                ++cc;
                            }
                        }
                    }

                    string st = getStringAttr(nt, TRIZ_STARTTEXT);
                    string et = getStringAttr(nt, TRIZ_ENDTEXT);
                    bool locked = getStringAttr(nt, TRIZ_LOCKED) == "yes";
                    bool lockable = getStringAttr(nt, TRIZ_LOCKABLE) == "yes";
                    bool oneway = getStringAttr(nt, TRIZ_FLOW) == TRIZ_ONEWAY;
                    string style = getStringAttr(nt, TRIZ_STYLE);
                    string name = getStringAttr(nt, TRIZ_NAME);
                    
                    // dashed directions do not create choices to
                    // destinations by names only by direction
                    bool quiet = style == TRIZ_DASHED;
                    
                    if (cc >= 2)
                    {
                        Room* r1 = findRoom(ids[0].toInt());
                        Room* r2 = findRoom(ids[1].toInt());

                        Direction d1 = parseDirection(ports[0].toString());
                        Direction d2 = parseDirection(ports[1].toString());

                        // direction can be overridden by special text
                        Direction d = parseDirection(st, false);
                        if (d) d1 = d;

                        d = parseDirection(et, false);
                        if (d) d2 = d;
                        
                        if (r1 && r2 && d1 && d2)
                        {
                            auto e = new Exit(r1, r2, d1);
                            e->_conditional = locked;
                            e->_oneshot = lockable;
                            e->_quiet = quiet;
                            e->_label = CapitaliseStart(name);
                            LOG3("connecting ", *e);
                            _map.add(e);

                            // one shot only applies in main direction
                            if (!oneway)
                            {
                                e = new Exit(r2, r1, d2);
                                e->_conditional = locked;
                                e->_quiet = quiet;
                                LOG3("connecting ", *e);
                                _map.add(e);
                            }
                        }
                        else
                        {
                            LOG1("bad connection ", nt->_tag);
                        }
                    }
                }
                else
                {
                    LOG3("skipping node ", nt->_tag);
                }
            }
        }
    }

    void internMap(NodeTag* root)
    {
        internMapRooms(root);
        internMapConnections(root);

        for (auto ci : _map.connections())
        {
            Exit* ei = (Exit*)ci;
        }
    }

    bool intern(char* s)
    {
        _np.parse(s);

        NodeTag* root = _np.root()->findTag(TRIZ_TRIZ);
        if (!root)
        {
            LOG1("no root node ", TRIZ_TRIZ);
            return false;
        }
        
        NodeTag* map = root->findTag(TRIZ_MAP);
        if (map)
        {
            internMap(map);
        }
        else
        {
            LOG1("no map node ", root->_tag);
            return false;
        }
        return true;
    }

    void rationaliseExits()
    {
        // map silly partial directions to NESW
        for (auto ci : _map.connections())
        {
            Exit* ei = (Exit*)ci;

            switch (ei->_d)
            {
            case dir_ene:
            case dir_ese:
                ei->_d = dir_e;
                break;
            case dir_sse:
            case dir_ssw:
                ei->_d = dir_s;
                break;
            case dir_wsw:
            case dir_wnw:
                ei->_d = dir_w;
                break;
            case dir_nnw:
            case dir_nne:
                ei->_d = dir_n;
                break;
            }
        }
    }
};

struct StrandEmitter
{
    typedef std::string string;

    typedef Trizx::Room Room;
    typedef Trizx::Exit Exit;
    typedef Trizx::Map::nodesT nodesT;
    
    Trizx&       _tx;
    bool         _imgTerms = true;
    bool         _audioTerms = true;

    // otherwise merge all words together
    bool         _useUnderscore = true;

    StrandEmitter(Trizx& tx) : _tx(tx)
    {
        _tx.rationaliseExits();
    }

    std::vector<string> ids;

    static bool isArticle(const string& s)
    {
        string s1 = ::toUpper(s);
        return s1 == "THE" || s1 == "A" || s1 == "AN";
    }

    static bool isUpperTerm(const char* s)
    {
        return isUpperOrAlpha(s);
    }
    
    static bool isUpperTerm(const string& s)
    {
        return isUpperTerm(s.c_str());
    }
    
    string makeName(Room* r, int type)
    {
        // the large crispy pizza PIZZA
        // type = 0 => pizza
        // type = 1 => large pizza
        // type = 2 => the large pizza
        // type = 3 => the large crispy pizza
        // type = 4 => PIZZA (or LARGEPIZZA)  // ID
        // type = 5 => PIZZA@ ROOM 
        
        std::vector<string> words;
        split(words, r->_name);

        string s;

        int uc = 0;
        int n = words.size();

        if (n > 0)
        {
            int i;
               
            // count uppercase terms on end
            for (i=n-1; i > 0; --i)
            {
                if (isUpperTerm(words[i])) ++uc;
                else break; // uppercase adjective ignore (eg AI Core)
            }

            // number of actual words not including terms
            int wc = n - uc;
            
            bool art = isArticle(words[0]);

            if (type == 4 || type == 5)
            {
                // reference name
                // is the first uppercase word if defined
                if (uc > 0)
                {
                    s = words[wc];
                }
                else
                {
                    int st = 0;
                    if (art) ++st;
                    s = words[st];
                    if (wc-1 > st)
                    {
                        s += '_';
                        s += words[wc-1];
                    }
                }

                // remove apostrophe from term names
                s = replaceAll(s, '\'', 0);
                
                if (type == 5)
                {
                    // form declaration; TERM@ WHATEVER
                    s += '@';
                    int i = wc+1;
                    if (i < n)
                    {
                        while (i < n)
                        {
                            s += ' ';
                            s += words[i];
                            ++i;
                        }
                    }
                    else
                    {
                        if (r->_inside) s += " INSIDE";
                        else s += " OUTSIDE";
                    }
                }

                s = ::toUpper(s);

                if (!_useUnderscore)
                {
                    s = replaceAll(s, "_", string());
                }
            }

            int st = 0;
            
            switch (type)
            {
            case 0:
                // base word
                s = words[wc-1];
                break;
            case 1:
                // first adj and base word
                if (art) ++st;
                s = words[st];
                if (wc-1 > st)
                {
                    s += ' ';
                    s += words[wc-1];
                }
                break;
            case 2:
                // art + first adj and base word
                if (art) { s = words[0]; ++st; s += ' '; }
                s += words[st];
                if (wc-1 > st)
                {
                    s += ' ';
                    s += words[wc-1];
                }                
                break;
            case 3:
                // all words including art
                s = unsplit(words, " ", st, wc);
                break;
            }
        }
            
        return s;
    }
    
    void bindID(Room* r)
    {
        if (r->_userID.empty())
        {
            string s = makeName(r, 4); // make ID

            if (::contains(ids, s))
            {
                // clash!
                int cc = 1;
                            
                for (;;)
                {
                    string s1 = s + std::to_string(++cc);
                    if (!::contains(ids, s1))
                    {
                        s = s1;
                        break;
                    }
                }
            }

            ids.push_back(s);
            r->_userID = s;
        }
    }

    void emit(std::ostream& os)
    {
        LOG3("emitting strand ", "");

        // pre-pass, generate iDS for locations
        for (auto ri : _tx._map.nodes()) bindID((Room*)ri);

        for (auto ni : _tx._map.nodes())
        {
            Room* ri = (Room*)ni;

            string imgterm;
            string auterm;

            string shortname = makeName(ri, 2);
            string longname = makeName(ri, 3);
            
            os << "//////////////////////// " << shortname << " ///////////\n\n";
            if (_imgTerms)
            {
                imgterm = ri->_userID + "IMG";
                os << imgterm << "\n";
                os << "\n";
            }

            if (_audioTerms)
            {
                auterm = ri->_userID + "AUDIO";
                os << auterm << "\n";
                os << "AUDIOSTOP\n";
                os << "\n";
            }

            os << "X" << ri->_userID << "\n";
            if (!ri->_desc.empty())
            {
                os << ri->_desc << "\n";
            }
            else
            {
                os << "You are in " << shortname << ".\n";
            }
            os << "\n";

            os << makeName(ri, 5); // form declaration
            os << "\n";


            // NB: maintain case of name
            os << "* name\n" << longname << "\n";

            if (!ri->_label.empty())
                os << "* label\n" << ri->_label << "\n";

            if (_imgTerms) os << "* img it\n" << imgterm << "\n";
            os << "* x it\n";

            if (_imgTerms) os << "> img it\n";
            if (_audioTerms) os << auterm << "\n";
            
            os << "X" << ri->_userID << "\n";

            // exits
            bool exitsDone = false;

            nodesT nodes;
            _tx._map.outNodes(ri, nodes);

            if (ri->_inside && nodes.size() == 1)
            {
                Room* rto = (Room*)nodes.front();
                if (!rto->_inside)
                {
                    // the one direction leads outside
                    os << "*+!= go out\n";
                    os << "GO" << rto->_userID << "\n";
                    exitsDone = true;
                }
            }

            Strings trygos;
            std::vector<Room*> trygosdest;
            
            if (!exitsDone)
            {
                Room* inplace = 0;
                int incount = 0;
                bool inblocked = false;
                bool hasin = false;
                
                for (auto ci : _tx._map.connections())
                {
                    Exit* ei = (Exit*)ci;
                    if (ei->_from == ri)
                    {
                        Room* rto = ei->to();

                        // raw name
                        string ds = Trizx::directionName(ei->_d);

                        // name to use
                        string dsuse;

                        // change from direction to base command
                        if (ds == "out") dsuse = "go out";
                        else dsuse = ds;

                        bool goinside = !ri->_inside && rto->_inside;

                        if (ei->_d == Trizx::dir_in)
                        {
                            goinside = true;
                            hasin = true;
                        }
                        
                        // a locked connection
                        // means it's blocked. 
                        bool blocked = ei->_conditional;
                        bool oneshot = ei->_oneshot;

                        // make per direction conditionals
                        string tryname = toUpper(ds) + rto->_userID;

                        string trygo = "TRYGO";
                        trygo += tryname;
                        
                        string cango = "CANGO";
                        cango += tryname;
                        
                        string go;
                        if (blocked)
                        {
                            // keep a list of trys 
                            trygos.push_back(tryname);
                            trygosdest.push_back(rto);
                            go = trygo;
                        }
                        else
                        {
                            go = "GO";
                            go += rto->_userID;

                        }

                        // emit direction
                        // which is made visible if quiet
                        if (ei->_quiet && !blocked)
                        {
                            os << "*=+! " << dsuse << "\n"; 
                        }
                        else
                        {
                            if (oneshot)
                            {
                                os << "*?!" << rto->_userID;
                            }
                            else
                            {
                                os << "*";
                            }
                            os << " " << dsuse << "\n";
                        }
                        os << go << "\n";

                        // emitted named direction
                        bool ok = false;

                        // we might have a label
                        string label = ei->_label;
                        string nolabel = " go ";
                        
                        if (!blocked && !ei->_quiet)
                        {
                            if (oneshot)
                            {
                                os << "*!=?!" << rto->_userID;
                            }
                            else
                            {
                                os << "*+!=";
                            }
                            ok = true;
                        }

                        // emit condition for blocked
                        if (blocked && !ei->_quiet)
                        {
                            os << "*+!=?(" << cango << " or !" << trygo << ")";
                            ok = true;
                        }

                        // emit condition only when cango is ok
                        // otherwise keep quiet.
                        if (blocked && ei->_quiet)
                        {
                            os << "*+!=?" << cango;
                            ok = true;
                        }

                        if (ok)
                        {
                            if (goinside)
                            {
                                nolabel += "into ";
                                
                                ++incount;
                                inplace = rto;
                                inblocked = blocked;
                            }
                            else if (rto->_endroom)
                            {
                                // if marked as endroom use "into" rather than
                                // "to". But this doesnt count as "in"
                                // as a direction which may be separate.
                                nolabel += "into ";
                            }
                            else
                            {
                                nolabel += "to ";
                            }

                            nolabel += rto->_userID;

                            os << nolabel;

                            if (!label.empty())
                            {
                                os << " # " << label;
                            }

                            os << "\n";
                            os << go << "\n";
                        }
                    }
                }

                if (incount == 1 && !hasin)
                {
                    // add additional silent "in" direction

                    string go;

                    if (inblocked)
                    {
                        string tryname = "IN" + inplace->_userID;
                        trygos.push_back(tryname);
                        trygosdest.push_back(inplace);
                        go = "TRYGO" + tryname;
                    }
                    else
                    {
                        go = "GO";
                        go += inplace->_userID;
                    }
                    
                    os << "* in\n";
                    os << go << "\n";
                }
            }
            os << "\n";

            int nt = trygos.size();
            for (int i = 0; i < nt; ++i)
            {
                const string& ti = trygos[i];
                const Room* ri = trygosdest[i];
                
                // emit also a TRYGO
                os << "CANGO" << ti << "\n\n";

                os << "TRYGO" << ti << "=\n";
                os << "*?CANGO" << ti << " GO" << ri->_userID << "\n";
                os << "* CANTGO" << ti << "\n";
                os << "\n";

                os << "CANTGO" << ti << "\n";
                os << "YOUNAME can't get in.\n";
                os << "\n";
            }

            os << "GO" << ri->_userID << "\n";
            os << "> put PLAYER in " << ri->_userID << "\n";
            os << "XHERE\n";
            os << "\n";


        }
    }
};


using namespace std;

int main(int argc, char** argv)
{
    Logged initLog;

    bool emitStrand = false;
    bool useUnderscore = true;
    
    const char* tfilename = 0;
    for (int i = 1; i < argc; ++i)
    {
        if (argv[i][0] == '-')
        {
            if (!stricmp(argv[i], "-d") && i < argc-1)
            {
                int d = atoi(argv[++i]);
                Logged::_logLevel = d;
            }
            else if (!stricmp(argv[i], "-strand"))
            {
                emitStrand = true;
            }
            else if (!stricmp(argv[i], "-nounderscore"))
            {
                useUnderscore = false;
            }
            else
            {
                cerr << "unrecognised option '" << argv[i] << "'\n";
            }
        }
        else
        {
            tfilename = argv[i];
        }
    }

    if (!tfilename)
    {
        fprintf(stderr, "Usage: %s [-d <level>] [-strand] [-nounderscore] <triz-file>\n", argv[0]);
        return -1;
    }

    FDLoad fd(tfilename, true);
    if (fd)
    {
        Trizx tx;
        char* s = (char*)fd._data;
        if (tx.intern(s))
        {
            if (emitStrand)
            {
                StrandEmitter e(tx);
                e._useUnderscore = useUnderscore;
                e.emit(cout);
            }
        }
        else
        {
            LOG1("problem with ", tfilename);
        }
    }
    else
    {
        LOG1("can't open '", tfilename << "'");
    }
    
    return 0;
}
