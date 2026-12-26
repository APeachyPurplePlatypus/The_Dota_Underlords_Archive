// src: str "point_template" / "CPointTemplate" (server.dll:0x4448f0)
// VScript class description for CPointTemplate (BEGIN_SCRIPTDESC block with its script-bound methods).
#include "../../include/source2/vscript/ivscript.h"
#include "../../include/source2/server_point_template.h"

BEGIN_SCRIPTDESC(CPointTemplate, CBaseEntity, "point_template")
    DEFINE_SCRIPTFUNC_NAMED(ScriptGetSpawnedEntities, "GetSpawnedEntities", "GetSpawnedEntities() : Get the list of the most recent spawned entities")
    DEFINE_SCRIPTFUNC_PARAMS(ScriptSetSpawnCallback, "SetSpawnCallback", "SetSpawnCallback( hCallbackFunc, hCallbackScope, hCallbackData ) : Set a callback for when the template spawns entities. The spawned entities will be passed in as an array.", "hCallbackFunc\0hCallbackScope")
    DEFINE_SCRIPTFUNC_NAMED(ScriptForceSpawn, "ForceSpawn", "ForceSpawn() : Spawns all of the entities the point_template is pointing at.")
    DEFINE_SCRIPTFUNC_NAMED(ScriptDeleteCreatedSpawnGroups, "DeleteCreatedSpawnGroups", "DeleteCreatedSpawnGroups() : Deletes any spawn groups that this point_template has spawned. Note: The point_template will not be deleted by this.")
END_SCRIPTDESC()
