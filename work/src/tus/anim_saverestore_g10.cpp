// src: RTTI (.?AV?$CMemberFunctor7@PEAVISaveRestoreFileSystem@@...@@);
//      server.dll:0x771c90, client.dll:0x729670 (80 B, exact-refs).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/anim_saverestore_g10.h"

template class CMemberFunctor7<
    ISaveRestoreFileSystem*, SaveRestoreAsyncWriteFn,
    CUtlEnvelope<const char*>, void*, int, bool, bool, FSAsyncControl_t__**, const char*,
    CRefCounted1<CFunctor, CRefCountServiceBase<1, CRefMT>>, CFuncMemPolicyNone>;
