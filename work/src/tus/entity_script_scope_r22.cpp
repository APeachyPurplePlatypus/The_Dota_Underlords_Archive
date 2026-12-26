// src: str "thisEntity" - EntityScriptScope::EnsureScope
//   server.dll:0xb1a6d0 / client.dll:0xa697d0 (174 B x 2 = 348 B)
#include <stddef.h>
#include <stdint.h>
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "source2/tier1/utlvector.h"

struct ScriptVariantVal {
    uint64_t m_value;  // +0x00
    uint16_t m_nType;  // +0x08
    uint16_t m_nFlags; // +0x0a

    ScriptVariantVal(void* pObj)
    {
        m_nType = 0x1f;
        m_nFlags = 0;
        m_value = reinterpret_cast<uint64_t>(pObj);
    }
    ~ScriptVariantVal()
    {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(reinterpret_cast<void*>(m_value));
        }
    }
};

struct ScriptVMVtbl {
    void* m_slotsBeforeCreate[0x78 / 8];
    void* (*CreateScope)(void* self, const char* pName, void* pParent); // +0x78
    void* m_slotsBetween[(0xf0 - 0x80) / 8];
    bool (*SetValue)(void* self, void* hScope, const char* pKey, ScriptVariantVal* pVal); // +0xf0
};
struct ScriptVMObj {
    ScriptVMVtbl* m_vtbl;
    void* CreateScope(const char* pName, void* pParent) { return m_vtbl->CreateScope(this, pName, pParent); }
    bool SetValue(void* hScope, const char* pKey, ScriptVariantVal* pVal) { return m_vtbl->SetValue(this, hScope, pKey, pVal); }
};

extern ScriptVMObj* g_pScriptVM;
extern uint8_t g_scriptInstanceMgr;

struct ScriptOwnerEntity {
    uint64_t m_fields[5];    // +0x00..+0x27
    void* m_hScriptInstance; // +0x28
};

struct EntityScriptScope {
    uint64_t m_fields[2];        // +0x00..+0x0f
    ScriptOwnerEntity* m_pOwner; // +0x10
    void* m_hScope;              // +0x18

    void EnsureScope();
};

void* RegisterScriptInstance(void* pMgr, EntityScriptScope* pScope, void* pUnused);

void EntityScriptScope::EnsureScope()
{
    if (!m_hScope) {
        m_hScope = g_pScriptVM->CreateScope(nullptr, nullptr);
        if (m_hScope) {
            if (!m_pOwner->m_hScriptInstance) {
                m_pOwner->m_hScriptInstance = RegisterScriptInstance(&g_scriptInstanceMgr, this, nullptr);
            }
            ScriptVariantVal val(m_pOwner->m_hScriptInstance);
            g_pScriptVM->SetValue(m_hScope, "thisEntity", &val);
        }
    }
}
