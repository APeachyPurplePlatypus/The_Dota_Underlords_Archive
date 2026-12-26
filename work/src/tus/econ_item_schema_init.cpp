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

// server.dll:0x9afbc0 / client.dll:0x9083d0 (553 B)
bool CEconItemSchema::BInitTextBuffer(CUtlBuffer& buffer, CUtlVector<CUtlString>* pVecErrors) {
    Reset();

    CPooledKeyValues* pPooledKV = nullptr;
    KeyValues* pKVRawDefinition = nullptr; // set for the pooled tree only: the other one is loaded and kept, but never read
    if (!econ_memory_optimization.GetInt()) {
        KeyValues* pKVKept = new KeyValues("CEconItemSchema");
        pKVKept->UsesEscapeSequences(true);
        if (!pKVKept->LoadFromBuffer(nullptr, buffer)) {
            pKVKept->deleteThis();
            pKVKept = nullptr;
        }
        m_bOwnsKVRawDefinition = false;
        m_pKVRawDefinition = pKVKept;
    } else {
        pPooledKV = CPooledKeyValues::LoadFromBuffer(true, nullptr, buffer);
        pKVRawDefinition = pPooledKV->m_pKeyValues;
    }

    bool bSuccess = false;
    if (pKVRawDefinition) {
        bSuccess = BInitSchema(pKVRawDefinition, pVecErrors);
    }
    if (pVecErrors) {
        pVecErrors->AddToTail(CUtlString("Error parsing keyvalues"));
    }
    if (pPooledKV) {
        delete pPooledKV;
    }
    return bSuccess;
}

// server.dll:0x9a7e10 / client.dll:0x9004a0 (353 B)
bool CEconItemDefinition::BInitFromKVWithPrefab(const KeyValues* pKVItem, CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors) {
    static CKeyValuesSymbol s_symPrefab("prefab");
    const char* pszPrefab = const_cast<KeyValues*>(pKVItem)->GetString(s_symPrefab, nullptr);
    KeyValues* pKVPrefab = pszPrefab ? schema.FindDefinitionPrefabByName(pszPrefab) : nullptr;

    CPooledKeyValues* pPooledKV = nullptr;
    KeyValues* pKVMerged;
    if (econ_memory_optimization.GetInt()) {
        pPooledKV = CPooledKeyValues::CopyAndMerge(pKVItem, pKVPrefab, KeyValues::MERGE_KV_OP_4);
        pKVMerged = pPooledKV->m_pKeyValues;
    } else {
        pKVMerged = pKVItem->MakeCopy();
        pKVMerged->MergeFrom(pKVPrefab, KeyValues::MERGE_KV_OP_4);
    }

    bool bSuccess = BInitFromKV(pKVMerged, schema, pVecErrors);
    if (econ_memory_optimization.GetInt()) {
        if (pPooledKV) {
            delete pPooledKV;
        }
    } else {
        m_pKVItem = pKVMerged;
    }
    return bSuccess;
}

// server.dll:0x9c0f90 / client.dll:0x919240 (463 B). guess: name
bool InitItemSchemaFromLocalFile(CEconItemSchema* pItemSchema) {
    KeyValues itemsGameKV("ItemsGameFile");
    if (itemsGameKV.LoadFromFile(g_pFullFileSystem, "scripts/items/items_game.txt", "GAME")) {
        CUtlBuffer buffer;
        itemsGameKV.WriteAsBinary(buffer);
        CUtlVector<CUtlString> vecErrors;
        bool bSuccess = pItemSchema->BInitBinaryBuffer(buffer, &vecErrors);
        if (!bSuccess) {
            for (int i = 0; i < vecErrors.Count(); ++i) {
                Warning("%s\n", vecErrors[i].Get());
            }
        }
        return bSuccess;
    }
    return false;
}

inline bool IDelayedSchemaData::InitializeSchemaInternal(CEconItemSchema* pItemSchema, CUtlBuffer& bufRawData, bool bInitAsBinary,
                                                         uint32_t nExpectedVersion) {
    DevMsg(2, "Applying new item schema, version %08X\n", nExpectedVersion);

    CUtlVector<CUtlString> vecErrors;
    bool bSuccess = bInitAsBinary ? pItemSchema->BInitBinaryBuffer(bufRawData, &vecErrors)
                                  : pItemSchema->BInitTextBuffer(bufRawData, &vecErrors);
    if (bSuccess) {
        // Check that we expected this
        uint32_t nOurVersion = pItemSchema->GetVersion();
        if (nExpectedVersion != 0 && nOurVersion != nExpectedVersion) {
            Warning("**WARNING** Item schema mismatch after update!\n");
            Warning("GC told us to expect %08X, we got %08X\n", nExpectedVersion, nOurVersion);
        }
    } else {
        Warning("**WARNING** Failed to apply item schema, falling back to local copy!\n");
        for (int i = 0; i < vecErrors.Count(); ++i) {
            Warning("%s\n", vecErrors[i].Get());
        }
        if (!InitItemSchemaFromLocalFile(pItemSchema)) {
            Warning("**WARNING** Failed to apply local copy of item schema. We have no valid schema. Economy will not function.\n");
        }
    }
    return bSuccess;
}

// server.dll:0x9c1160 / client.dll:0x919410 (437 B)
bool DelayedSchemaData_HTTPResponseData::InitializeSchema(CEconItemSchema* pItemSchema) {
    if (!m_bValid) {
        return false;
    }
    return InitializeSchemaInternal(pItemSchema, m_bufRawData, false, m_nExpectedVersion);
}
