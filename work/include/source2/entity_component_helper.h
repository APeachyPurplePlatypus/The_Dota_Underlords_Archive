#pragma once
// The per-component helper singleton of the entity system.
// src: RTTI .?AV?$CEntityComponentHelperT@V<Component>@@V?$CEntityComponentHelper{Contained,Referenced}@V<Component>@@@@@@;
//      server.dll:0xa7070, 0xa7320, 0xada30, 0x814b90, 0x866c50, 0xb3cb90 (the instances)
//      server.dll:0xa4de0, 0xa5060, 0xa52e0, 0x6f9e90, 0x700050, 0x7034a0 (the body components: base helper and script description)
#include <stdint.h>

struct ScriptClassDesc_t;
class CEntityComponentHelper;

// guess: member names; only the two pointers written by the helper are known.
struct EntityComponentClassInfo_t {
    const char* m_pszNames[13];           // +0x00 guess: contents
    ScriptClassDesc_t* m_pScriptDesc;     // +0x68 src: CBodyComponent stores its description here (server.dll:0xa3d00, str "Body Component Scriptdesc")
    CEntityComponentHelper* m_pBaseHelper; // +0x70 src: a body component stores the helper of its base class here (server.dll:0xa5102)
};

// guess: member names.
class CEntityComponentHelper {
public:
    CEntityComponentHelper() : m_nReserved08(0), m_pClassInfo(nullptr), m_nFlags(0) {}
    virtual void Unk_0(); // slots 0..3 guess: signatures; not reconstructed
    virtual void Unk_1();
    virtual void Unk_2();
    virtual void Unk_3();
    virtual bool CreateComponent(void* pEntity, void** ppComponent);  // slot 4
    virtual void DestroyComponent(void* pEntity, void** ppComponent); // slot 5

    int32_t m_nReserved08;                    // +0x08
    EntityComponentClassInfo_t* m_pClassInfo; // +0x10
    int32_t m_nFlags;                         // +0x18 guess: name
    CEntityComponentHelper* m_pNext;          // +0x20 set by the initialiser that links the helper
    bool m_bReserved28;                       // +0x28
};

// What a component class tells its helper unless it says otherwise. guess: name of the struct and of its members
struct EntityComponentHelperInfo {
    enum { HELPER_FLAGS = 0 }; // stored at +0x18: 0x43ff for the body components, -1 for CScriptComponent. guess: meaning
    static CEntityComponentHelper* GetBaseHelper(); // src: server.dll:0x95270, client.dll:0x742a0 (returns null)
    static ScriptClassDesc_t* GetScriptDescription() { return nullptr; }
};

template <typename T>
class CEntityComponentHelperContained : public CEntityComponentHelper {};
template <typename T>
class CEntityComponentHelperReferenced : public CEntityComponentHelper {};

template <typename T, typename BASE>
class CEntityComponentHelperT : public BASE {
public:
    CEntityComponentHelperT() {
        this->m_pClassInfo = T::GetClassInfo();
        this->m_bReserved28 = false;
    }
    bool CreateComponent(void* pEntity, void** ppComponent) override;
    void DestroyComponent(void* pEntity, void** ppComponent) override;

    static CEntityComponentHelperT* Instance(); // guess: name
};

template <typename T, typename BASE>
CEntityComponentHelperT<T, BASE>* CEntityComponentHelperT<T, BASE>::Instance() {
    static CEntityComponentHelperT s_Helper;
    static bool s_bClassInfoReady = false;
    if (!s_bClassInfoReady) {
        s_bClassInfoReady = true;
        EntityComponentClassInfo_t* pClassInfo = T::GetClassInfo();
        pClassInfo->m_pBaseHelper = T::GetBaseHelper();
        pClassInfo->m_pScriptDesc = T::GetScriptDescription();
        s_Helper.m_nFlags = T::HELPER_FLAGS;
    }
    return &s_Helper;
}

extern CEntityComponentHelper* g_pFirstEntityComponentHelper; // src: server.dll:0x1298e88; guess: name

// One static object per component links its helper into the list. guess: name; it stores nothing itself.
template <typename HELPER>
struct CEntityComponentHelperRegister {
    CEntityComponentHelperRegister() {
        CEntityComponentHelper* pHelper = HELPER::Instance();
        pHelper->m_pNext = g_pFirstEntityComponentHelper;
        g_pFirstEntityComponentHelper = pHelper;
    }
};
