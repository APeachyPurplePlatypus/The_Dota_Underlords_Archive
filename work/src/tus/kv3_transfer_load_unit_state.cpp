// The KV3 loader of a pointer to a unit state: a new instance, or null for a null value
// src: str "CDACUnitState", "Failed to allocate an instance of a class" (server.dll:0xc5f80)

#define SCHEMA_MODULE_FILE_NAME "server.dll"
#include "source2/kv3_transfer_load_schema_class.h"
#include "source2/dac_unit_state.h"

template <> const char* KV3LoadSchemaClass<CDACUnitState>::GetName() { return "CDACUnitState"; }

template struct KV3LoadStructHelper<CDACUnitState*>;
template int CUtlVector<CDACUnitState*>::InsertMultipleBefore(int, int);
