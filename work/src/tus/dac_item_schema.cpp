// src: RTTI (.?AVCDACItemSchema@@); str "No %s file found. May be unable to create items.\n", "CEconItemSchema";
//      disasm server.dll:0x287a10 & client.dll:0x6a8260 (263 B, 68 insns, 2-DLL twin = 526 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/dac_item_schema.h"

bool CDACItemSchema::BInit(const char* pszFile, const char* pszPathID, CUtlVector<CUtlString>* pErrors) {
    Reset();
    CDACLoadedSchemaKV* pLoaded = nullptr;
    KeyValues* pKV;
    if (g_pSchemaEngineMode->m_nMode == 0) {
        pKV = g_pSchemaKVLoader->LoadKV(pszFile, true, "CEconItemSchema", pszPathID);
        m_pKVRawDefinition = pKV;
        m_bOwnsKVRawDefinition = true;
    } else {
        pLoaded = LoadSchemaKVBinary(true, g_pSchemaFileSystem, pszFile, pszPathID, nullptr, nullptr);
        pKV = pLoaded->m_pKV;
    }
    uint8_t bRes = 0;
    if (pKV) {
        bRes = BInitSchema(pKV, pErrors);
    } else {
        Warning("No %s file found. May be unable to create items.\n", pszFile);
    }
    if (pLoaded) {
        delete pLoaded;
    }
    return bRes != 0;
}
