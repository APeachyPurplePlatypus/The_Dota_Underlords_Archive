#pragma once
// src: src/tier1/convar.cpp (`host.dll:0x2a24d0`, `0x2a2b00` 3-ch, `0x2a2c30`, `0x2a7bb0`)
// Reconstructed Source 2 Tier1 header: tier1_convar_reg.h (3-DLL shared ConVar/schema registration).

#include <stddef.h>
#include <stdint.h>

class ConCommandRegBase;

class IConCommandBaseAccessor {
public:
    virtual bool RegisterConCommandBase(ConCommandRegBase* pVar) = 0;
};

class ICvarHost {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual int AllocateDLLIdentifier() = 0;                                // +0x58 (slot 11)
    virtual void RegisterConCommand(ConCommandRegBase* pCommandBase) = 0;   // +0x60 (slot 12)
    virtual void UnregisterConCommand(ConCommandRegBase* pCommandBase) = 0; // +0x68 (slot 13)
    virtual void UnregisterConCommands(int id) = 0;                         // +0x70 (slot 14)
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void ProcessQueuedMaterialThreadConVarSets() = 0;               // +0x110 (slot 34)
    virtual void UnregisterConCommandCallbacks(int id) = 0;                 // +0x118 (slot 35)
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void RegisterConCommandCallbacks() = 0;                         // +0x158 (slot 43)
};

class ConCommandRegBase {
public:
    virtual ~ConCommandRegBase() = 0;                                       // +0x00 (slot 0)
    virtual bool IsCommand() const = 0;                                     // +0x08 (slot 1)
    virtual bool IsFlagSet(uint64_t flag) const = 0;                        // +0x10 (slot 2)
    virtual void Slot3() = 0;                                               // +0x18 (slot 3)
    virtual void AddFlags(uint64_t flags) = 0;                              // +0x20 (slot 4)
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Init() = 0;                                                // +0x60 (slot 12)

    ConCommandRegBase* m_pNext;    // +0x08
    bool m_bRegistered;            // +0x10
    bool m_bInitialized;           // +0x11
    const char* m_pszName;         // +0x18
    const char* m_pszHelpString;   // +0x20
    uint64_t m_nFlags;             // +0x28
};
static_assert(sizeof(ConCommandRegBase) == 0x30, "ConCommandRegBase size");

struct DeferredConVarRef_t {
    void Init(const char* pName, bool bIgnoreMissing); // src: host.dll:0x2a2fc0
};

struct DeferredConVarRefString_t {
    char* m_pString;
    void Purge(); // src: host.dll:0x2a20e0
    ~DeferredConVarRefString_t() {
        if (m_pString != nullptr) {
            Purge();
        }
    }
};

struct DeferredConVarRefNode_t {
    DeferredConVarRefString_t m_Name; // +0x00
    bool m_bIgnoreMissing;            // +0x08
    DeferredConVarRef_t* m_pRef;      // +0x10
    DeferredConVarRefNode_t* m_pNext; // +0x18
};
static_assert(sizeof(DeferredConVarRefNode_t) == 0x20, "DeferredConVarRefNode_t size");

class CDefaultAccessor : public IConCommandBaseAccessor {
public:
    bool RegisterConCommandBase(ConCommandRegBase* pVar) override; // src: host.dll:0x2a24d0 (24B x3)
};

extern ICvarHost* g_pCVarTier1;                             // src: host.dll:0x3a7c88
extern CDefaultAccessor s_DefaultAccessorTier1;             // src: host.dll:0x397760
extern void* g_pSchemaSystemTier1;                          // src: host.dll:0x3a7d90
extern bool s_bSchemaModuleRegisteredTier1;                 // src: host.dll:0x3a92fc

void RegisterSchemaModuleInternal(void* pSchemaSystem);                               // src: host.dll:0x2a7be0
void ConVar_RegisterTier1(uint64_t nCVarFlag, IConCommandBaseAccessor* pAccessor);    // src: host.dll:0x2a2b00
void ConVar_UnregisterTier1();                                                        // src: host.dll:0x2a2c30
void RegisterSchemaModuleOnceTier1();                                                 // src: host.dll:0x2a7bb0
