// src: public Source SDK 2013 / TF2 econ_item_schema.cpp (BInitBinaryBuffer, BInitTextBuffer), econ_item_system.cpp
//      (IDelayedSchemaData); str "CEconItemSchema", "Error parsing keyvalues", "Applying new item schema, version %08X\n".
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def.h"
#include "source2/econ_item_schema.h"
#include "source2/delayed_schema_http_response.h"
#include "source2/filesystem.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/keyvalues_pooled.h"

extern IFileSystem* g_pFullFileSystem; // server.dll:0x1254320, client.dll:0x111bc20
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);          // tier0.dll
extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // tier0.dll

// Keep the parsed keys only in a temporary pool. src: str "econ_memory_optimization", constructed at server.dll:0x89df0
extern ConVar econ_memory_optimization; // server.dll:0x128de00

// server.dll:0x9af9d0 / client.dll:0x9081e0 (496 B)
bool CEconItemSchema::BInitBinaryBuffer(CUtlBuffer& buffer, CUtlVector<CUtlString>* pVecErrors) {
    Reset();

    CPooledKeyValues* pPooledKV = nullptr;
    KeyValues* pKVRawDefinition;
    if (!econ_memory_optimization.GetInt()) {
        pKVRawDefinition = new KeyValues("CEconItemSchema");
        pKVRawDefinition->UsesEscapeSequences(true);
        if (!pKVRawDefinition->ReadAsBinary(buffer)) {
            pKVRawDefinition->deleteThis();
            pKVRawDefinition = nullptr;
        }
        m_bOwnsKVRawDefinition = false;
        m_pKVRawDefinition = pKVRawDefinition;
    } else {
        pPooledKV = CPooledKeyValues::LoadFromBinary(true, buffer);
        pKVRawDefinition = pPooledKV->m_pKeyValues;
    }

    bool bSuccess = false;
    if (pKVRawDefinition) {
        bSuccess = BInitSchema(pKVRawDefinition, pVecErrors);
    }
    // added after a successful parse as well
    if (pVecErrors) {
        pVecErrors->AddToTail(CUtlString("Error parsing keyvalues"));
    }
    if (pPooledKV) {
        delete pPooledKV;
    }
    return bSuccess;
}
