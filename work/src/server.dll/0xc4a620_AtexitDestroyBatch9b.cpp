// src: atexit destructors for global ConVar (2 x 190 B) and CAutoGameSystem subclasses
//      (3 x 108 B) in server.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
//      Matched callees:
//        server.dll:0x993490 (free string buffer in CVValue_t / operator delete[]),
//        server.dll:0x8cd980, 0x09a860 (CLagCompensationManager members),
//        server.dll:0x297ee0, 0x1f9ec0 (CFlexSceneFileManager members),
//        server.dll:0x9631e0, 0xbe8da0 (CSoundEmitterSystem members).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared tier1 vector raw helper ----
struct CServerPurgedVectorRaw9b {
    int32_t m_Size;             // +0x00
    int32_t m_Align04;          // +0x04
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    void ReleaseMemory() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerPurgedVectorRaw9b() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};
static_assert(sizeof(CServerPurgedVectorRaw9b) == 0x18, "CServerPurgedVectorRaw9b size");

struct CServerUtlMemoryRaw9b {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~CServerUtlMemoryRaw9b() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(CServerUtlMemoryRaw9b) == 0x10, "CServerUtlMemoryRaw9b size");

// ---- Family 1: 190 B ConVar atexit destructors (2 RVAs / 380 B) ----
void ServerConVarFreeString(void* pStr); // src: server.dll:0x993490

class IConVar {
public:
    virtual void SetValuePlaceholder() = 0; // non-dtor pure virtual keeps vtable slot without emitting base dtor
};

class ConCommandBase {
public:
    virtual ~ConCommandBase() {}

    ConCommandBase* m_pNext;       // +0x08
    bool m_bRegistered;            // +0x10
    const char* m_pszName;         // +0x18
    const char* m_pszHelpString;   // +0x20
    int64_t m_nFlags;              // +0x28
};
static_assert(sizeof(ConCommandBase) == 0x30, "ConCommandBase size");

struct CVValue9b_t {
    char* m_pszString;   // +0x00
    int32_t m_StringLen; // +0x08
    float m_fValue;      // +0x0c
    int32_t m_nValue;    // +0x10
};
static_assert(sizeof(CVValue9b_t) == 0x18, "CVValue9b_t size");

class ConVar : public ConCommandBase, public IConVar {
public:
    virtual void SetValuePlaceholder() override {}

    virtual ~ConVar() {
        if (m_Value.m_pszString) {
            ServerConVarFreeString(m_Value.m_pszString);
            m_Value.m_pszString = nullptr;
        }
    }

    ConVar* m_pParent;                        // +0x38
    const char* m_pszDefaultValue;            // +0x40
    CVValue9b_t m_Value;                      // +0x48
    float m_fMinVal;                          // +0x60
    float m_fMaxVal;                          // +0x64
    bool m_bHasMin;                           // +0x68
    bool m_bHasMax;                           // +0x69
    CServerPurgedVectorRaw9b m_fnCallbacks;   // +0x70
};
static_assert(sizeof(ConVar) == 0x88, "ConVar size");

// guess: global ConVar names from their .data RVAs
extern ConVar g_ConVar_125b270;
extern ConVar g_ConVar_125b1e0;

// server.dll:0xc4a620 (190 B)
void __cdecl AtexitDestroyConVar_125b270() { g_ConVar_125b270.~ConVar(); }
// server.dll:0xc4a6e0 (190 B)
void __cdecl AtexitDestroyConVar_125b1e0() { g_ConVar_125b1e0.~ConVar(); }

// ---- Family 2: 108 B CAutoGameSystem atexit destructors (3 RVAs / 324 B) ----
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CAutoGameSystem : public IGameSystem {
public:
    const char* m_pName; // +0x08
};
static_assert(sizeof(CAutoGameSystem) == 0x10, "CAutoGameSystem size");

// CLagCompensationManager members (server.dll:0xc44ab0)
void LagCompDestroy_8cd980(void* pObj); // src: server.dll:0x8cd980
void LagCompDestroy_09a860(void* pObj); // src: server.dll:0x09a860

struct CLagCompMemMember {
    int32_t m_Size;              // +0x00
    int32_t m_Align04;           // +0x04
    CServerUtlMemoryRaw9b m_mem; // +0x08..+0x18
    ~CLagCompMemMember() { LagCompDestroy_09a860(this); }
};

struct CLagCompTailMember {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    ~CLagCompTailMember() { LagCompDestroy_8cd980(this); }
};

class CLagCompensationManager9b : public CAutoGameSystem {
public:
    uint64_t m_nField10;              // +0x10
    uint64_t m_nField18;              // +0x18
    CLagCompMemMember m_member20;     // +0x20..+0x38
    uint64_t m_nField38;              // +0x38
    uint64_t m_nField40;              // +0x40
    uint64_t m_nField48;              // +0x48
    uint64_t m_nField50;              // +0x50
    uint64_t m_nField58;              // +0x58
    uint64_t m_nField60;              // +0x60
    uint64_t m_nField68;              // +0x68
    CLagCompTailMember m_member70;    // +0x70..+0x80
};

// CFlexSceneFileManager members (server.dll:0xc45310)
void FlexSceneDestroy_297ee0(void* pObj); // src: server.dll:0x297ee0
void FlexSceneDestroy_1f9ec0(void* pObj); // src: server.dll:0x1f9ec0

struct CFlexSceneInnerMember {
    int32_t m_Size;              // +0x00
    int32_t m_Align04;           // +0x04
    CServerUtlMemoryRaw9b m_mem; // +0x08..+0x18
    ~CFlexSceneInnerMember() { FlexSceneDestroy_1f9ec0(this); }
};

struct CFlexSceneOuterMember {
    CFlexSceneInnerMember m_inner; // +0x00..+0x10
    ~CFlexSceneOuterMember() { FlexSceneDestroy_297ee0(this); }
};

class CFlexSceneFileManager9b : public CAutoGameSystem {
public:
    uint64_t m_nField10;             // +0x10
    uint64_t m_nField18;             // +0x18
    CFlexSceneOuterMember m_member;  // +0x20..+0x30
};

// CSoundEmitterSystem members (server.dll:0xc45500)
void SoundEmitterDestroy_be8da0(void* pObj); // src: server.dll:0xbe8da0
void SoundEmitterDestroy_9631e0(void* pObj); // src: server.dll:0x9631e0

struct CSoundEmitterFirstMember {
    uint64_t m_aFields[16];
    ~CSoundEmitterFirstMember() { SoundEmitterDestroy_be8da0(this); }
};

struct CSoundEmitterSecondMember {
    int32_t m_Size;              // +0x00
    int32_t m_Align04;           // +0x04
    CServerUtlMemoryRaw9b m_mem; // +0x08..+0x18
    ~CSoundEmitterSecondMember() { SoundEmitterDestroy_9631e0(this); }
};

class CSoundEmitterSystem9b : public CAutoGameSystem {
public:
    uint64_t m_nState10;                    // +0x10
    CSoundEmitterFirstMember m_first;       // +0x18..+0x98
    CSoundEmitterSecondMember m_second;     // +0x98..+0xa8
};

// guess: global system instance names matching server.dll RVAs
extern CLagCompensationManager9b g_LagCompensationManager; // server.dll:0x11f9a10
extern CFlexSceneFileManager9b g_FlexSceneFileManager;     // server.dll:0x11fa480
extern CSoundEmitterSystem9b g_SoundEmitterSystem;         // server.dll:0x11fa5c0

// server.dll:0xc44ab0 (108 B)
void __cdecl AtexitDestroyLagCompensationManager() { g_LagCompensationManager.~CLagCompensationManager9b(); }
// server.dll:0xc45310 (108 B)
void __cdecl AtexitDestroyFlexSceneFileManager() { g_FlexSceneFileManager.~CFlexSceneFileManager9b(); }
// server.dll:0xc45500 (108 B)
void __cdecl AtexitDestroySoundEmitterSystem() { g_SoundEmitterSystem.~CSoundEmitterSystem9b(); }
