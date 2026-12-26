// src: str "CUtlRBTree<struct CUtlMap<class CUtlString,short,int,class CDefCaselessCUtlStringLess>::Node_t,int,...>::NewNode"
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// client.dll:0xbae1b0 CUtlRBTree<CUtlMap<CUtlString,short,int,CDefCaselessCUtlStringLess>::Node_t,...>::NewNode (593 B)

#include <stdint.h>
#include "include/utlstring_copy.h"
#include "include/utlmap_tree.h"

// src: str "class CDefCaselessCUtlStringLess" (public/tier1/utlstring.h; caseless CUtlString less functor)
class CDefCaselessCUtlStringLess {
public:
    CDefCaselessCUtlStringLess() {}
    CDefCaselessCUtlStringLess(int) {}
    bool operator()(const CUtlString& lhs, const CUtlString& rhs) const;
};

typedef CUtlMap<CUtlString, short, int, CDefCaselessCUtlStringLess> CaselessStringShortMap_t;
template int CaselessStringShortMap_t::CTree::NewNode(CaselessStringShortMap_t::Node_t const*);
