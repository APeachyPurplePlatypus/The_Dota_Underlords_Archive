#pragma once
// src: RTTI (.?AVCEconTool_ItemRedemption@@, .?AVIEconTool@@ via econ_dynamic_recipe.h);
//      str ("usage", "redemption", "");
//      disasm server.dll:0x99cd00 / client.dll:0x8de590 (315 B x2, inline jle magic-static guard).
// Standalone Source 2 CEconTool_ItemRedemption header (reads econ_dynamic_recipe.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "econ_dynamic_recipe.h"

struct CEconKeyStringPool {
    void Intern(uint64_t& outHandle, const char* pszStr, int nLen);
};
extern CEconKeyStringPool* g_pEconKeyStringPool;

struct CEconKeyString {
    uint64_t m_Handle;

    void Set(const char* pszStr) {
        int nLen = pszStr ? static_cast<int>(strlen(pszStr)) : 0;
        uint64_t tmp;
        g_pEconKeyStringPool->Intern(tmp, pszStr, nLen);
        m_Handle = tmp;
    }

    void Clear() {
        uint64_t tmp;
        g_pEconKeyStringPool->Intern(tmp, nullptr, 0);
        m_Handle = tmp;
    }
};
static_assert(sizeof(CEconKeyString) == 0x08, "CEconKeyString size");

struct CEconToolSymId {
    uint32_t m_Id;
    explicit CEconToolSymId(const char* pszName);
};
static_assert(sizeof(CEconToolSymId) == 0x04, "CEconToolSymId size");

struct CEconToolKeyValues {
    CEconToolKeyValues* FindKey(uint32_t unSym);
    const char* GetString(const char* pszKeyName, const char* pszDefault = "", void* pUnused0 = nullptr, void* pUnused1 = nullptr);
};

struct CEconToolErrorVec {
    int32_t m_Size;
};

extern bool EconTool_BaseInitFromKV(IEconTool* pTool, CEconToolKeyValues* pKV, CEconToolErrorVec* pVecErrors);

class CEconTool_ItemRedemption : public IEconTool {
public:
    CEconKeyString m_sRedemption;     // +0x48 (IEconTool base members now real: econ_item_tools.h)

    bool BInitFromKV(CEconToolKeyValues* pKV, CEconToolErrorVec* pVecErrors);
};
static_assert(offsetof(CEconTool_ItemRedemption, m_sRedemption) == 0x48, "CEconTool_ItemRedemption::m_sRedemption");
static_assert(sizeof(CEconTool_ItemRedemption) == 0x50, "CEconTool_ItemRedemption size");
