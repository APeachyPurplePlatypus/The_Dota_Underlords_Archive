// src: str "CUtlRBTree<struct CUtlMap<class CUtlString,class panorama::IUIEvent *,unsigned short,bool (__cdecl*)(class CUtlString const &,class CUtlString const &)>::Node_t,unsigned short,...>::NewNode"
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// client.dll:0x94a140 CUtlRBTree<CUtlMap<CUtlString,panorama::IUIEvent*,unsigned short>::Node_t,...>::NewNode (624 B)

#include <stdint.h>
#include "include/utlstring_copy.h"
#include "include/utlmap_tree.h"

namespace panorama {
class IUIEvent; // src: RTTI panorama::IUIEvent (pointer value only)
}

typedef CUtlMap<CUtlString, panorama::IUIEvent*, unsigned short, bool (*)(CUtlString const&, CUtlString const&)> StringUIEventMap_t;
template unsigned short StringUIEventMap_t::CTree::NewNode(StringUIEventMap_t::Node_t const*);
