// Link-time (/GL) group: CEntityKeyValuesSaveRestoreOps::Save (server.dll:0x731f50, 148 B) and ::Restore (server.dll:0x731ff0, 263 B).
// src: RTTI .?AVCEntityKeyValuesSaveRestoreOps@@
// NOT MATCHING YET, no row: their real callee LogKeyValues (server.dll:0x732120, 881 B; one swapped pair of instructions). It has to be
// in the link: the link drops its first argument in both callers.
#include "source2/server_entity_key_values.h"
#include "include/entity_key_values_save_restore.h"
