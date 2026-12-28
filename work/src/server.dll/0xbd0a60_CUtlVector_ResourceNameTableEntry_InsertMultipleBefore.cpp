// src: CUtlVector<ResourceNameTableEntry_t>::InsertMultipleBefore(int, int);
//      called by CResourceNameTable::AddResourceName (server.dll:0xbd06f0, client.dll:0xbf2180);
//      server.dll:0xbd0a60 (364 B, 6 chunks), client.dll:0xbf24f0 (364 B, 6 chunks).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1_resource_name_table.h"
#include "source2/tier1/utlvector.h"

template int CUtlVector<ResourceNameTableEntry_t>::InsertMultipleBefore(int, int);
