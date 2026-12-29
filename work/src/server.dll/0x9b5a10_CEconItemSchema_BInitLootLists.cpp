// src: RTTI .?AVCEconItemSchema@@ (vtable slot 1: server.dll:0x9b5a10, client.dll:0x90e230; 1083 B x2);
//      str "All lootlists must have names.", "Duplicate lootlist name (%s) found!";
//      public TF2 econ_item_schema.cpp CEconItemSchema::BInitLootLists.
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/econ_item_schema.h"
#include "source2/econ_loot_list_definition.h"
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/utlstring.h"

static char* DuplicateLootListName(const char* pName) {
    int nLength = static_cast<int>(strlen(pName));
    size_t nAllocationSize = static_cast<size_t>(nLength) + 1;
    char* pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nAllocationSize));
    strcpy(pCopy, pName);
    return pCopy;
}

static int InsertDefaultLootList(CUtlDict<CEconLootListDefinition, int>& dict, const char* pName) {
    const char* pCopy = DuplicateLootListName(pName);
    return dict.m_Elements.Insert(pCopy);
}

#define SCHEMA_INIT_CHECK(expr, ...) \
    if (!(expr)) { \
        CUtlString strError; \
        strError.Format(__VA_ARGS__); \
        if (pVecErrors) { \
            pVecErrors->AddToTail(strError); \
        } \
        return false; \
    }

bool CEconItemSchema::BInitLootLists(KeyValues* pKVLootLists, CUtlVector<CUtlString>* pVecErrors, bool bAllowUnknown) {
    if (pKVLootLists) {
        FOR_EACH_TRUE_SUBKEY(pKVLootLists, pKVLootList) {
            const char* pszListName = pKVLootList->GetName();
            SCHEMA_INIT_CHECK(pszListName != nullptr, "All lootlists must have names.");

            const CEconLootListDefinition* pExisting = nullptr;
            if (m_mapLootLists.Count() > 0) {
                int iIdx = m_mapLootLists.Find(pszListName);
                if (m_mapLootLists.IsValidIndex(iIdx)) {
                    pExisting = &m_mapLootLists[iIdx];
                }
            }
            SCHEMA_INIT_CHECK(pExisting == nullptr, "Duplicate lootlist name (%s) found!", pszListName);

            InsertDefaultLootList(m_mapLootLists, pszListName);
        }

        FOR_EACH_TRUE_SUBKEY(pKVLootLists, pKVLootList) {
            const char* pszListName = pKVLootList->GetName();
            int iIdx = m_mapLootLists.Find(pszListName);
            if (m_mapLootLists.IsValidIndex(iIdx)) {
                CEconLootListDefinition& lootList = m_mapLootLists[iIdx];
                if (!lootList.BInitFromKV(pKVLootList, *this, pVecErrors, bAllowUnknown)) {
                    if (!pVecErrors) {
                        return false;
                    }
                }
            }
        }
    }

    return !pVecErrors || pVecErrors->Count() == 0;
}
