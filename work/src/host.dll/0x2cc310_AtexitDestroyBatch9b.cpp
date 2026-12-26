// src: atexit destructors for global ConVar (2 x 190 B) in host.dll (tier1 domain);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
//      Matched callee: host.dll:0x1ee360 (ConVar CVValue_t string free).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

struct CHostPurgedVectorRaw9b {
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

    ~CHostPurgedVectorRaw9b() {
        m_Size = 0;
        ReleaseMemory();
        ReleaseMemory();
    }
};

void HostConVarFreeString(void* pStr); // src: host.dll:0x1ee360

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

struct HostCVValue9b_t {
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
            HostConVarFreeString(m_Value.m_pszString);
            m_Value.m_pszString = nullptr;
        }
    }

    ConVar* m_pParent;                      // +0x38
    const char* m_pszDefaultValue;          // +0x40
    HostCVValue9b_t m_Value;                // +0x48
    float m_fMinVal;                        // +0x60
    float m_fMaxVal;                        // +0x64
    bool m_bHasMin;                         // +0x68
    bool m_bHasMax;                         // +0x69
    CHostPurgedVectorRaw9b m_fnCallbacks;   // +0x70
};
static_assert(sizeof(ConVar) == 0x88, "ConVar size");

// guess: global ConVar names from their .data RVAs
extern ConVar g_ConVar_3a9180;
extern ConVar g_ConVar_3a90f0;

// host.dll:0x2cc310 (190 B)
void __cdecl AtexitDestroyConVar_3a9180() { g_ConVar_3a9180.~ConVar(); }
// host.dll:0x2cc3d0 (190 B)
void __cdecl AtexitDestroyConVar_3a90f0() { g_ConVar_3a90f0.~ConVar(); }
