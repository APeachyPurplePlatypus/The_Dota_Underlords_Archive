// src: str + RTTI (all 26 unbound client.dll Panorama UI event arg-list builders: 19 game + 7 panorama;
//                  skips the 7 already-linked on-recipe rows in 0x093700_panorama_BuildEventArgList.cpp);
//      disasm client.dll:0x093190..0xb2c5b0 (49/54/59/61/112 B, calling FormatUIEventArgTypes @ 0xaf5110).
// Canonical recipe: area=game & area=panorama (14.29.30037, --profile valve, /Iwork/include;
//      reuses read-only tier1_containers.h; keeps panorama_event.h read-only).

#include "source2/panorama_event_arglist.h"

// Matches tier1_rbtree_newnode_instances.cpp & panorama_uievent_instances.cpp identically (0 ODR)
class PlayerSlot_t {
public:
    PlayerSlot_t() : m_nSlot(0) {}
    uint8_t m_nSlot;
};

class item_definition_index_t {
public:
    uint32_t m_nValue;
};

namespace panorama {

// 1-arg builders (49 B x 8)
template CUtlString BuildUIEventArgList1<uint32_t>(const char*);            // client.dll:0x093190 ("uint32")
template CUtlString BuildUIEventArgList1<const char*>(const char*);         // client.dll:0x0c8100 ("string")
template CUtlString BuildUIEventArgList1<bool>(const char*);                // client.dll:0x0d20e0 ("bool")
template CUtlString BuildUIEventArgList1<uint64_t>(const char*);            // client.dll:0x11a080 ("uint64")
template CUtlString BuildUIEventArgList1<float>(const char*);               // client.dll:0x14b0b0 ("float")
template CUtlString BuildUIEventArgList1<IUIEvent*>(const char*);           // client.dll:0x93d110 ("event")
template CUtlString BuildUIEventArgList1<uint8_t>(const char*);             // client.dll:0xb17b50 ("uint8")
template CUtlString BuildUIEventArgList1<EPanelEventSource_t>(const char*);  // client.dll:0xb2be20 ("paneleventsource")

// 2-arg same-type builders (54 B x 2)
template CUtlString BuildUIEventArgList2<bool, bool>(const char*);                 // client.dll:0x0d67a0 ("bool", "bool")
template CUtlString BuildUIEventArgList2<const char*, const char*>(const char*);   // client.dll:0x1399a0 ("string", "string")

// 2-arg distinct-type builders (61 B x 14)
template CUtlString BuildUIEventArgList2<uint32_t, bool>(const char*);             // client.dll:0x130a90 ("uint32", "bool")
template CUtlString BuildUIEventArgList2<uint32_t, int32_t>(const char*);          // client.dll:0x133d80 ("uint32", "int32")
template CUtlString BuildUIEventArgList2<const char*, float>(const char*);         // client.dll:0x1650e0 ("string", "float")
template CUtlString BuildUIEventArgList2<uint64_t, uint32_t>(const char*);         // client.dll:0x19f090 ("uint64", "uint32")
template CUtlString BuildUIEventArgList2<int32_t, float>(const char*);             // client.dll:0x1eb1a0 ("int32", "float")
template CUtlString BuildUIEventArgList2<int32_t, bool>(const char*);              // client.dll:0x211760 ("int32", "bool")
template CUtlString BuildUIEventArgList2<bool, int32_t>(const char*);              // client.dll:0x2326a0 ("bool", "int32")
template CUtlString BuildUIEventArgList2<uint64_t, int32_t>(const char*);          // client.dll:0x6c6050 ("uint64", "int32")
template CUtlString BuildUIEventArgList2<int32_t, const char*>(const char*);       // client.dll:0x941060 ("int32", "string")
template CUtlString BuildUIEventArgList2<float, IUIEvent*>(const char*);           // client.dll:0xb2bf50 ("float", "event")
template CUtlString BuildUIEventArgList2<const char*, IUIEvent*>(const char*);     // client.dll:0xb2c110 ("string", "event")
template CUtlString BuildUIEventArgList2<const char*, bool>(const char*);          // client.dll:0xb2c350 ("string", "bool")
template CUtlString BuildUIEventArgList2<ScrollBehavior_t, bool>(const char*);     // client.dll:0xb2c4b0 ("scrollbehavior", "bool")
template CUtlString BuildUIEventArgList2<bool, const char*>(const char*);          // client.dll:0xb2c5b0 ("bool", "string")

// 3-arg builders (59 B x 1 + 112 B x 1)
template CUtlString BuildUIEventArgList3<const char*, const char*, const char*>(const char*); // client.dll:0x93efc0 ("string" x 3)
template CUtlString BuildUIEventArgList3<uint32_t, PlayerSlot_t, item_definition_index_t>(const char*); // client.dll:0x134a10 ("uint32", PlayerSlot_t, item_definition_index_t)

} // namespace panorama
