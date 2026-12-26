// Link-time (/GL) group: CEntityKeyValuesSaveRestoreOps::Save (client.dll:0x6f3bd0, 148 B) and ::Restore (client.dll:0x6f3c70, 263 B).
// src: RTTI .?AVCEntityKeyValuesSaveRestoreOps@@
// NOT MATCHING YET, no row: their real callee LogKeyValues (client.dll:0x6f3da0, 881 B; one swapped pair of instructions). It has to be
// in the link: the link drops its first argument in both callers.
#include "source2/client_info_visibility_box.h"
#include "include/entity_key_values_save_restore.h"
