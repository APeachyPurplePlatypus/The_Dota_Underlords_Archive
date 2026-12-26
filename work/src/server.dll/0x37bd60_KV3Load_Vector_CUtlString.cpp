// src: disasm server.dll:0x37bd60 (KV3Load_Vector<CUtlString>, 377 B, 3 chunks);
//      calls out-of-line CUtlVector<CUtlString>::InsertMultipleBefore (server.dll:0xa1290) and KV3Load_String (server.dll:0xb5ef20).
#include "source2/kv3_transfer_load.h"

extern template int CUtlVector<CUtlString>::InsertMultipleBefore(int, int);

// src: guess - KV3Load_Vector<CUtlString> using KV3Load_StructElements loop form (IsValid() && nOut < nCount)
void KV3Load_Vector_CUtlString(CKV3TransferLoadContext* pContext, const KeyValues3* pValue, CUtlVector<CUtlString>& out) {
    int nCount = pValue->GetType() == KV3_TYPE_ARRAY ? pValue->GetArrayElementCount() : 0;
    if (pContext->m_pUnknown58) {
        CUtlString* pMemory = static_cast<CUtlString*>(KV3Load_AllocElements(pContext, sizeof(CUtlString), nCount));
        if (pMemory)
            KV3Load_SetContextMemory(out.m_Memory, pMemory, out.Count(), nCount);
    }
    out.SetCountNonDestructively(nCount);
    if (out.Count() > 0)
        KV3Load_StructElements(pContext, pValue, out.Count(), out.Base());
}
