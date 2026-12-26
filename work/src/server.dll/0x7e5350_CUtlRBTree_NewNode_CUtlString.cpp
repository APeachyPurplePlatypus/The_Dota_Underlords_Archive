// src: str "CUtlRBTree<class CUtlString,unsigned short,bool (__cdecl*)(class CUtlString const &,class CUtlString const &),class CUtlMemory<struct UtlRBTreeNode_t<class CUtlString,unsigned short>,unsigned short> >::NewNode"
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// server.dll:0x7e5350 CUtlRBTree<CUtlString,unsigned short>::NewNode (610 B)

#include <stdint.h>
#include "include/utlstring_copy.h"
#include "include/utlmap_tree.h"

template unsigned short CUtlRBTree<CUtlString, unsigned short, bool (*)(CUtlString const&, CUtlString const&), CUtlMemory<UtlRBTreeNode_t<CUtlString, unsigned short>, unsigned short> >::NewNode(CUtlString const*);
