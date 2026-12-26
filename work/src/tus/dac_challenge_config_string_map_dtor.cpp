// DACChallengeConfig_t: the map at +0x68, string -> string; the destructor of its tree
// src: the parser of a configuration (server.dll:0x1911f0, client.dll:0x685f90: "disabled", "random_weight", "game_modes") inserts into
//      the member (0x1914b7, client 0x686257), the destructor of the configuration destroys it (0x1f0daa, client 0x6a9ffa). Stored name in
//      NewNode (server.dll:0x1fe0b4, client.dll:0x6b2524): CUtlMap<class CUtlString,class CUtlString,int,class CDefLess<class CUtlString> >.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

// server.dll:0x1f1530, client.dll:0x6aa3b0 (307 B)
typedef CUtlMap<CUtlString, CUtlString, int, CDefLess<CUtlString> > StringMap_t;
template CUtlRBTree<StringMap_t::Node_t, int, StringMap_t::CKeyLess>::~CUtlRBTree();
