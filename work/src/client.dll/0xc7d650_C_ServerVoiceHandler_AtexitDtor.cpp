// Atexit destructor of the static C_ServerVoiceHandler (client.dll:0x10b9a10; class name: RTTI of the vtable 0xe79130 the
// object holds in .data). It destroys the hash map at +0x48, then the vector at +0x08.
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/saverestore_hashmap_ops.h"
#include "../../include/source2/tier1/utlvector.h"

class C_ServerVoiceHandler {
public:
    virtual void v00(); // guess: placeholder; no virtual destructor (no vtable store at exit)

    CUtlVector<void*> m_vecVoiceData;               // +0x08 guess: name
    uint64_t m_nState20;                            // +0x20 guess: these five words are not touched here
    uint64_t m_nState28;                            // +0x28
    uint64_t m_nState30;                            // +0x30
    uint64_t m_nState38;                            // +0x38
    uint64_t m_nState40;                            // +0x40
    CUtlHashMapSave<uint32_t, uint32_t> m_mapVoice; // +0x48 guess: name
};
static_assert(offsetof(C_ServerVoiceHandler, m_mapVoice) == 0x48, "C_ServerVoiceHandler::m_mapVoice");

C_ServerVoiceHandler g_ServerVoiceHandler; // src: client.dll:0x10b9a10, destructor client.dll:0xc7d650 (name guess)
