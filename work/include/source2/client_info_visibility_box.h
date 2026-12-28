#pragma once
// src: RTTI (.?AVC_InfoVisibilityBox@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_InfoVisibilityBox, sizeof 1264, 3 fields)
// Canonical Source 2 C_InfoVisibilityBox header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "fieldtype.h"

extern void InfoVisBox_BaseEntityUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0

extern void InfoVisBox_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540

// Typed reads of the spawn key values (guess: names; the lookup is inlined in client.dll:0x28bec4..0x28bf4c).
extern const CEntityKeyValues::KeyValueInfo_t g_NullEntityKeyValue; // src: client.dll:0x1190d60
extern bool EntityKeyValueToBool(const CEntityKeyValues::KeyValueInfo_t* pValue, bool* pOut); // src: client.dll:0x280450

inline int FindEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == nKeyHash) {
            return i;
        }
    }
    return -1;
}

inline const CEntityKeyValues::KeyValueInfo_t& GetEntityKeyValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nIndex = FindEntityKeyValue(pKV, nKeyHash);
    return (nIndex >= 0) ? pKV->m_Values[nIndex] : g_NullEntityKeyValue;
}

// src: guess - client.dll:0x600240 accepts nonempty C strings from the spawn keys.
inline const char* GetNonemptyEntityKeyValueString(CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const auto& value = GetEntityKeyValue(pKV, nKeyHash);
    if (value.m_nType == FIELD_CSTRING) {
        const char* pszValue = static_cast<const char*>(value.m_pValue);
        if (pszValue && *pszValue) {
            return pszValue;
        }
    }
    return pszDefault;
}

inline bool GetEntityKeyValueBool(CEntityKeyValues* pKV, uint32_t nKeyHash, bool bDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    bool bValue;
    if (value.m_nType != 0 && EntityKeyValueToBool(&value, &bValue)) {
        return bValue;
    }
    return bDefault;
}

class C_InfoVisibilityBox : public C_BaseEntity {
public:
    uint32_t m_nCullingBox; // +0x04d8 guess: name (not in the schema); the box ISceneSystem::AddCullingBox returned, 0 without one
    int32_t m_nMode;      // +0x04dc (1244)
    Vector m_vBoxSize;    // +0x04e0 (1248)
    bool m_bEnabled;      // +0x04ec (1260)
    uint8_t m_nAlign4ED[3];// +0x04ed..+0x04f0

    void UpdateVisibilityBox(); // src: client.dll:0x28c0b0

    void OnSpawn(CEntityKeyValues* pKV); // vtable slot 7: client.dll:0x28be90
    void UpdateOnRemove();      // src: client.dll:0x28bf80
    void OnPostAnimUpdate();    // src: client.dll:0x28c230
};
static_assert(offsetof(C_InfoVisibilityBox, m_nMode) == 0x4dc, "C_InfoVisibilityBox::m_nMode");
static_assert(offsetof(C_InfoVisibilityBox, m_vBoxSize) == 0x4e0, "C_InfoVisibilityBox::m_vBoxSize");
static_assert(offsetof(C_InfoVisibilityBox, m_bEnabled) == 0x4ec, "C_InfoVisibilityBox::m_bEnabled");
static_assert(sizeof(C_InfoVisibilityBox) == 1264, "C_InfoVisibilityBox size");
