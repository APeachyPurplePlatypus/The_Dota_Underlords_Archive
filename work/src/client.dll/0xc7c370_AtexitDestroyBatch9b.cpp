// src: atexit destructors for global CAutoGameSystem+CUtlLinkedList16 (2 x 220 B) and
//      ConVar (2 x 190 B) in client.dll (tier1 domain >= 0xa44650);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
//      Matched callee: client.dll:0x286480 (ConVar CVValue_t string free).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Family 1: 220 B CAutoGameSystem + CUtlLinkedList16 atexit destructors (2 RVAs / 440 B) ----
struct CClientLinkedListNode16 {
    uint64_t m_Element;  // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
};
static_assert(sizeof(CClientLinkedListNode16) == 0x10, "CClientLinkedListNode16 size");

struct CClientUtlLinkedList16 {
    CClientLinkedListNode16* m_pMemory; // +0x00
    int32_t m_nAllocationCount;         // +0x08
    int32_t m_nGrowSize;                // +0x0c
    uint16_t m_Head;                    // +0x10
    uint16_t m_Tail;                    // +0x12
    uint16_t m_FirstFree;               // +0x14
    uint16_t m_ElementCount;            // +0x16
    uint16_t m_NumAlloc;                // +0x18
    uint16_t m_LastAlloc;               // +0x1a

    void RemoveAll() {
        if (m_LastAlloc == 0xffff) {
            return;
        }
        uint16_t i = m_Head;
        uint16_t next;
        while (i != 0xffff) {
            next = m_pMemory[i].m_Next;
            CClientLinkedListNode16& internalElem = m_pMemory[i];
            internalElem.m_Previous = i;
            internalElem.m_Next = next == 0xffff ? m_FirstFree : next;
            i = next;
        }
        if (m_Head != 0xffff) {
            m_FirstFree = m_Head;
        }
        m_Head = 0xffff;
        m_Tail = 0xffff;
        m_ElementCount = 0;
    }

    ~CClientUtlLinkedList16() {
        RemoveAll();
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CAutoGameSystem : public IGameSystem {
public:
    const char* m_pName; // +0x08
};

class CClientLinkedListGameSystem9b : public CAutoGameSystem {
public:
    uint64_t m_nField10;            // +0x10
    CClientUtlLinkedList16 m_list;  // +0x18
};

// guess: global game system names from prompt / client.dll RVAs
extern CClientLinkedListGameSystem9b g_WeaponList;        // client.dll:0x10b5280
extern CClientLinkedListGameSystem9b g_GlowOverlaySystem; // client.dll:0x10be4c0

// client.dll:0xc7c370 (220 B)
void __cdecl AtexitDestroyWeaponList() { g_WeaponList.~CClientLinkedListGameSystem9b(); }
// client.dll:0xc7ff90 (220 B)
void __cdecl AtexitDestroyGlowOverlaySystem() { g_GlowOverlaySystem.~CClientLinkedListGameSystem9b(); }

// ---- Family 2: 190 B ConVar atexit destructors (2 RVAs / 380 B) ----
struct CClientPurgedVectorRaw9b {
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

    ~CClientPurgedVectorRaw9b() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

void ClientConVarFreeString(void* pStr); // src: client.dll:0x286480

class IConVar {
public:
    virtual void SetValuePlaceholder() = 0; // non-dtor pure virtual avoids extra base dtor thunk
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

struct ClientCVValue9b_t {
    char* m_pszString;   // +0x00
    int32_t m_StringLen; // +0x08
    float m_fValue;      // +0x0c
    int32_t m_nValue;    // +0x10
};

class ConVar : public ConCommandBase, public IConVar {
public:
    virtual void SetValuePlaceholder() override {}

    virtual ~ConVar() {
        if (m_Value.m_pszString) {
            ClientConVarFreeString(m_Value.m_pszString);
            m_Value.m_pszString = nullptr;
        }
    }

    ConVar* m_pParent;                        // +0x38
    const char* m_pszDefaultValue;            // +0x40
    ClientCVValue9b_t m_Value;                // +0x48
    float m_fMinVal;                          // +0x60
    float m_fMaxVal;                          // +0x64
    bool m_bHasMin;                           // +0x68
    bool m_bHasMax;                           // +0x69
    CClientPurgedVectorRaw9b m_fnCallbacks;   // +0x70
};
static_assert(sizeof(ConVar) == 0x88, "ConVar size");

// guess: global ConVar names from their .data RVAs
extern ConVar g_ConVar_112d800;
extern ConVar g_ConVar_112d770;

// client.dll:0xc87700 (190 B)
void __cdecl AtexitDestroyConVar_112d800() { g_ConVar_112d800.~ConVar(); }
// client.dll:0xc877c0 (190 B)
void __cdecl AtexitDestroyConVar_112d770() { g_ConVar_112d770.~ConVar(); }
