// src: RTTI (.?AVCSaveRestoreFileData@@);
//      disasm server.dll:0x727460 (86 B), client.dll:0x6ec010 (86 B).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/saverestore_file_data.h"

CSaveRestoreFileData::CSaveRestoreFileData() = default;
