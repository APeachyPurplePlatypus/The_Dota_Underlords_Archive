// src: str "point_value_remapper" / "CPointValueRemapper" (class registration strings),
//      "Enable", "Disable", "SetMomentumType", "SetMomentumModifier", "SetSnapValue",
//      "SetEngageDistance", "SetDisengageistance" [sic] (input names); disasm server.dll:0x90b110 (1,027 B).
// Entity class registration getter of CPointValueRemapper in the shared-header form (source2/entity_class_init.h)
// with its input table (source2/entity_class_inputs.h).
#include "source2/entity_class_inputs.h"
#include "source2/schema_class_ops.h"
#include "source2/server_point_value_remapper.h"

template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>(); // src: server.dll:0x427f00 (script description getter of CBaseEntity)

namespace ServerEntityClassInit {
using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(CBaseEntity); // src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line)

// src: str "point_value_remapper" / "CPointValueRemapper"; info static server.dll:0x12b9f70, schema binding 0x11cc510, datamap 0x11d6018
IMPLEMENT_ENTITY_CLASS_INFO(CPointValueRemapper, CBaseEntity, "point_value_remapper", "CPointValueRemapper",
                            &SchemaClassBindingStorage<CPointValueRemapper>::s_Binding, &CPointValueRemapper::m_DataMap);

// src: server.dll:0x90b110 (1,027 B): getter; all 7 handlers (0x90d400, 0x90d4f0, 0x910a10..0x910cb0)
//      through 4-arg adapter server.dll:0x3c67e0.
DECLARE_ENTITY_CLASS(CPointValueRemapper);
ENTITY_CLASS_GETTER_INPUTS(CPointValueRemapper, CBaseEntity,
                           DEFINE_ENTITY_INPUT("Enable", CPointValueRemapper, InputEnable),
                           DEFINE_ENTITY_INPUT("Disable", CPointValueRemapper, InputDisable),
                           DEFINE_ENTITY_INPUT("SetMomentumType", CPointValueRemapper, InputSetMomentumType),
                           DEFINE_ENTITY_INPUT("SetMomentumModifier", CPointValueRemapper, InputSetMomentumModifier),
                           DEFINE_ENTITY_INPUT("SetSnapValue", CPointValueRemapper, InputSetSnapValue),
                           DEFINE_ENTITY_INPUT("SetEngageDistance", CPointValueRemapper, InputSetEngageDistance),
                           DEFINE_ENTITY_INPUT("SetDisengageistance", CPointValueRemapper, InputSetDisengageDistance))
} // namespace ServerEntityClassInit
