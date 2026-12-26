// src: RTTI .?AVC_BaseAnimatingController@@; schema C_BaseAnimatingController (sizeof 0x450) in work/schemas/client.dll.json;
//      str "CNetworkedQuantizedFloat".
// client.dll:0x2f9f00 (312 B): schema class ops of C_BaseAnimatingController (ops 0..6). Constructor 0x5f3d20, copy
// assignment 0x2f8b80 and the destructor 0x5f4100 are out of line (op 3: null test, destructor, sized free); op 0
// registers the quantized playback rate (field 5) and the two interpolation histories the schema cannot describe
// (fields 21, 22: type-scope slot 16); op 6 is the virtual binding of slot 0.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_base_animating_controller.h"
#include "source2/client_wrapped_interpolated_var.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_BaseAnimatingController::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_BaseAnimatingController> Fields_t;
    Fields_t::s_Fields[5].m_pSchemaType = pScope->FindType_Atomic("CNetworkedQuantizedFloat", sizeof(CNetworkedQuantizedFloat),
                                                                 alignof(CNetworkedQuantizedFloat));
    Fields_t::s_Fields[21].m_pSchemaType = pScope->FindType_Bitfield();
    Fields_t::s_Fields[22].m_pSchemaType = pScope->FindType_Bitfield();
}

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<C_BaseAnimatingController>(int, void*, const void*);
