// CDAC_Modifier_MaelstromChain (RTTI, vtable server.dll:0xd8d388): the map at +0x870, unit -> number; the destructor of its tree
// src: the deleting destructor server.dll:0x281790 passes the member; 0x2735a0 inserts into it through NewNode 0x2818c0, which has the
//      stored name CUtlMap<class CDAC_NPC *,int,int,class CDefLess<class CDAC_NPC *> >. The linker folded trees of other elements of the
//      same size into it, among them the map at +0x330 of CEconItemSchema (~CEconItemSchema, 0x29869e).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmap.h"

class CDAC_NPC;

// server.dll:0x2817e0 (221 B)
typedef CUtlMap<CDAC_NPC*, int, int, CDefLess<CDAC_NPC*> > UnitNumberMap_t;
template CUtlRBTree<UnitNumberMap_t::Node_t, int, UnitNumberMap_t::CKeyLess>::~CUtlRBTree();
