// src: script descriptor name "Script_Trigger" / "Trigger", "Fires off this entity's OnTrigger responses." (server.dll:0x42d21a)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/engine_entity_script_p24.h"
#include "../../include/source2/server_entities.h"
#include "../../include/source2/variant.h"

// guess: class name; the method is a member of CBaseEntity
class CBaseEntityScriptMethods : public CBaseEntity {
public:
    void Script_Trigger();
};

// server.dll:0x435bb0 (80 B)
void CBaseEntityScriptMethods::Script_Trigger()
{
    CVariant value;
    static_cast<CEntityInstanceSaveOps*>(static_cast<CEntityInstance*>(this))->FireOutputByName("Trigger", nullptr, nullptr, &value, 0);
}
