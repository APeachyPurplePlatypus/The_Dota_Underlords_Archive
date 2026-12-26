// src: str "CUtlRBTree<struct CUtlMap<class CUtlString,class CUtlString,int,class CDefLess<class CUtlString> >::Node_t,int,...>::NewNode"
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// server.dll:0x1fdf70 CUtlRBTree<CUtlMap<CUtlString,CUtlString,int,CDefLess<CUtlString>>::Node_t,...>::NewNode (610 B)

#include <stdint.h>
#include "include/utlstring_copy.h"
#include "include/utlmap_tree.h"

typedef CUtlMap<CUtlString, CUtlString, int, CDefLess<CUtlString> > StringStringMap_t;
template int StringStringMap_t::CTree::NewNode(StringStringMap_t::Node_t const*);
