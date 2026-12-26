#pragma once
// src: public/tier1/convar.h, tier1/convar.cpp
//      host.dll:0x2a29a0..0x2a2ac4 (ConVar::ChangeStringValue, 292B x3);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 header: tier1/tier1_convar_ops.h (standalone tier1 header).

#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../tier0_memalloc.h"

class IConVarOpsBase {
public:
    virtual void ICV_Slot0() = 0;
    virtual void ICV_Slot1() = 0;
};

typedef void (*FnConVarChangeCallback_t)(IConVarOpsBase* pVar, const char* pOldValue, float flOldValue);

class CConCommandOpsBase {
public:
    virtual ~CConCommandOpsBase() = 0; // +0x00 (slot 0)
    virtual bool IsCommand() const = 0;
    virtual bool IsFlagSet(uint64_t nFlag) const = 0;
    virtual bool IsFlagSetV(uint64_t nFlag) const = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual const char* GetName() const = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void RegisterCommand() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual bool ClampValue(float& flValue) = 0;
    virtual void ChangeStringValue(const char* pTempVal, float flOldValue) = 0; // +0xa8 (slot 21)

    CConCommandOpsBase* m_pNext; // +0x08
    bool m_bRegistered;          // +0x10
    bool m_bIsPlaceholder;       // +0x11
    const char* m_pszName;       // +0x18
    const char* m_pszHelpString; // +0x20
    uint64_t m_nFlags;           // +0x28
};
static_assert(sizeof(CConCommandOpsBase) == 0x30, "CConCommandOpsBase size");

struct ConVarOpsValue_t {
    char* m_pszString;      // +0x00 (+0x48)
    int32_t m_StringLength; // +0x08 (+0x50)
    float m_fValue;         // +0x0c (+0x54)
    union {
        int32_t m_nValue;   // +0x10 (+0x58)
        uint8_t m_Color[4]; // +0x10 (+0x58)
    };
};
static_assert(sizeof(ConVarOpsValue_t) == 0x18, "ConVarOpsValue_t size");

struct CConVarCallbackMemory {
    FnConVarChangeCallback_t* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};

struct CConVarCallbackList {
    int32_t m_Size;
    CConVarCallbackMemory m_Memory;

    int Count() const { return m_Size; }
    FnConVarChangeCallback_t& operator[](int i) { return m_Memory.m_pMemory[i]; }
};
static_assert(sizeof(CConVarCallbackList) == 0x18, "CConVarCallbackList size");

class CConVarOps : public CConCommandOpsBase, public IConVarOpsBase {
public:
    CConVarOps* m_pParent;                   // +0x38
    const char* m_pszDefaultValue;           // +0x40
    ConVarOpsValue_t m_Value;                // +0x48..+0x60
    float m_fMinVal;                         // +0x60
    float m_fMaxVal;                         // +0x64
    bool m_bHasMin;                          // +0x68
    bool m_bHasMax;                          // +0x69
    CConVarCallbackList m_fnChangeCallbacks; // +0x70..+0x88

    virtual void ChangeStringValue(const char* pTempVal, float flOldValue) override; // src: host.dll:0x2a29a0 (292B x3)
};
static_assert(offsetof(CConVarOps, m_pParent) == 0x38, "CConVarOps::m_pParent");
static_assert(offsetof(CConVarOps, m_Value) == 0x48, "CConVarOps::m_Value");
static_assert(offsetof(CConVarOps, m_fnChangeCallbacks) == 0x70, "CConVarOps::m_fnChangeCallbacks");
static_assert(sizeof(CConVarOps) == 0x88, "CConVarOps size");

class ICvarOpsSystem {
public:
    virtual void CVarSlot0() = 0; virtual void CVarSlot1() = 0; virtual void CVarSlot2() = 0; virtual void CVarSlot3() = 0;
    virtual void CVarSlot4() = 0; virtual void CVarSlot5() = 0; virtual void CVarSlot6() = 0; virtual void CVarSlot7() = 0;
    virtual void CVarSlot8() = 0; virtual void CVarSlot9() = 0; virtual void CVarSlot10() = 0; virtual void CVarSlot11() = 0;
    virtual void CVarSlot12() = 0; virtual void CVarSlot13() = 0; virtual void CVarSlot14() = 0; virtual void CVarSlot15() = 0;
    virtual void CVarSlot16() = 0; virtual void CVarSlot17() = 0; virtual void CVarSlot18() = 0; virtual void CVarSlot19() = 0;
    virtual void CVarSlot20() = 0; virtual void CVarSlot21() = 0; virtual void CVarSlot22() = 0; virtual void CVarSlot23() = 0;
    virtual void CallGlobalChangeCallbacks(CConVarOps* pVar, const char* pOldString, float flOldValue) = 0; // +0xc0 (slot 24)
};

extern ICvarOpsSystem* g_pCVarOps; // src: host.dll:0x3a7c88
