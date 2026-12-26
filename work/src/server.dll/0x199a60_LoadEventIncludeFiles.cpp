// src: guess - KV3 event file include loader (server.dll:0x199a60, client.dll:0x68e190; str "includes", "GAME", "Can't load event file %s - %s")

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/kv3.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

bool LoadKV3FromFile(KeyValues3* pKV, CUtlString* pError, const char* pszPathID, const char* pszFilename); // src: server.dll:0xb63dc0

static void AppendErrorLine(CUtlString* pError, const char* pszMessage) {
    pError->Append(pszMessage);
    pError->Append('\n');
}

// src: guess - appends pRoot and each file in its "includes" array to pAllKVs (tracking newly allocated KVs in pOwnedKVs)
bool LoadEventIncludeFiles(KeyValues3* pRoot, CUtlVector<KeyValues3*>* pOwnedKVs, CUtlVector<KeyValues3*>* pAllKVs,
                           CUtlString* pError) {
    pAllKVs->AddToTail(pRoot);
    KeyValues3* pIncludes = pRoot->FindMemberStatic(0x10dcef43u, "includes");
    if (!pIncludes) {
        return true;
    }
    KeyValues3* pEntry;
    for (KeyValues3::ArrayIter it = pIncludes->GetArrayIter(); it.GetCurrent(pEntry); it.Advance()) {
        const char* pszFilename = pEntry->GetString("");
        KeyValues3* pIncluded = new KeyValues3(static_cast<uint8_t>(1));
        CUtlString sLoadError;
        if (!LoadKV3FromFile(pIncluded, &sLoadError, "GAME", pszFilename)) {
            delete pIncluded;
            AppendErrorLine(pError, CFmtStr1024("Can't load event file %s - %s", pszFilename, sLoadError.Get()));
            return false;
        }
        pOwnedKVs->AddToTail(pIncluded);
        pAllKVs->AddToTail(pIncluded);
    }
    return true;
}
