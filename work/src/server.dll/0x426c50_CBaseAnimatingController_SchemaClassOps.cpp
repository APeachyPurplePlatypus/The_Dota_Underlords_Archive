// src: RTTI .?AVCBaseAnimatingController@@; schema CBaseAnimatingController (sizeof 0x338) in work/schemas/server.dll.json;
//      str "CNetworkedQuantizedFloat".
// server.dll:0x426c50 (260 B): schema class ops of CBaseAnimatingController (ops 0..6). Constructor 0x6faac0, copy
// assignment 0x4375b0 and the destructor 0x6fad70 are out of line (op 3: null test, destructor, sized free); op 0
// registers the quantized playback rate (field 5); op 6 is the virtual binding of slot 0.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_animating_controller.h"
#include "source2/client_wrapped_interpolated_var.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CBaseAnimatingController::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CBaseAnimatingController>::s_Fields[5].m_pSchemaType = pScope->FindType_Atomic(
        "CNetworkedQuantizedFloat", sizeof(CNetworkedQuantizedFloat), alignof(CNetworkedQuantizedFloat));
}

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CBaseAnimatingController>(int, void*, const void*);
