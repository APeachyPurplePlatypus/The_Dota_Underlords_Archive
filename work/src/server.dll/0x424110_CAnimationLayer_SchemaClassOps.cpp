// src: RTTI .?AVCAnimationLayer@@; schema CAnimationLayer (sizeof 0xb0) in work/schemas/server.dll.json;
//      str "CNetworkedQuantizedFloat".
// server.dll:0x424110 (272 B): schema class ops of the server CAnimationLayer (ops 0..6). Constructor 0x6ecc30 and the
// copy 0x6ed720 are out of line (op 1 tests for self-assignment first); ops 3 / 5 re-store the vtable; op 0 registers
// the quantized playback rate (field 2); op 6 is the virtual binding of slot 0.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_animating_controller.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CAnimationLayer::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CAnimationLayer>::s_Fields[2].m_pSchemaType = pScope->FindType_Atomic(
        "CNetworkedQuantizedFloat", sizeof(CNetworkedQuantizedFloat), alignof(CNetworkedQuantizedFloat));
}

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAnimationLayer>(int, void*, const void*);
