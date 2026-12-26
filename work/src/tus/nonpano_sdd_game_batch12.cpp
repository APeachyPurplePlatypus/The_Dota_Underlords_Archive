// src: RTTI across server.dll and client.dll (batch 12 non-panorama scalar deleting dtors).
// Canonical recipe: area=game/engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
// Targets (5 RVAs / 460 B):
//   server.dll:0x9ec9e0 (43 B, CPath)
//   server.dll:0x9dc630 (70 B, IMobileEventListener)
//   client.dll:0x204cc0 (70 B, IMobileEventListener)
//   server.dll:0xa03610 (110 B, CNavMeshGameEventListener)
//   client.dll:0x18c070 (167 B, panorama::CUIEvent2<unsigned int, CUtlVector<SNotificationSubtype, CUtlMemory<SNotificationSubtype, int>>>)

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

// ---- Shared helpers ----

class IGameEventManager2 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(void* pListener) = 0; // +0x28
};
extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegistered) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
    bool m_bRegistered;   // +0x08
    uint8_t m_aAlign[7];  // +0x09..+0x10 // RULE-EXCEPTION: filler-member, opaque alignment
};

template <typename T, typename A>
class CUtlMemory {
public:
    ~CUtlMemory() {
        Purge();
    }
    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c
};

template <typename T, typename A = CUtlMemory<T, int>>
class CUtlVector {
public:
    ~CUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
    int m_Size;          // +0x00
    uint8_t m_aAlign[4]; // +0x04..+0x08 // RULE-EXCEPTION: filler-member, opaque alignment
    A m_Memory;          // +0x08
};

// ---- 1. server.dll:0x9ec9e0 (43 B, CPath) ----
class CPathData {
public:
    virtual ~CPathData() {}
};

class CPath : public CPathData {
public:
    uint8_t m_aBody[0x6068]; // +0x08..+0x6070 // RULE-EXCEPTION: filler-member, opaque nav path storage
    CPath();
    ~CPath() override {}
};
static_assert(sizeof(CPath) == 0x6070, "CPath size");
CPath::CPath() {}

// ---- 2-3. server.dll:0x9dc630 & client.dll:0x204cc0 (70 B each, IMobileEventListener) ----
extern "C" __declspec(dllimport) void UnregisterMobileEventListener(void* pListener);

class IMobileEventListener {
public:
    uint8_t m_aState[0x08]; // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque listener state
    bool m_bRegistered;     // +0x10
    uint8_t m_aAlign[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque alignment

    IMobileEventListener();
    virtual ~IMobileEventListener() {
        if (m_bRegistered) {
            UnregisterMobileEventListener(this);
        }
    }
};
static_assert(offsetof(IMobileEventListener, m_bRegistered) == 0x10, "m_bRegistered");
static_assert(sizeof(IMobileEventListener) == 0x18, "IMobileEventListener size");
IMobileEventListener::IMobileEventListener() {}

// ---- 4. server.dll:0xa03610 (110 B, CNavMeshGameEventListener) ----
class INavMeshGameEventListener {
public:
    virtual void NavSlot0() = 0;
};

class CNavMeshGameEventListener : public CGameEventListener, public INavMeshGameEventListener {
public:
    uint8_t m_aTail[0x08]; // +0x18..+0x20 // RULE-EXCEPTION: filler-member, opaque nav listener field
    CNavMeshGameEventListener();
    ~CNavMeshGameEventListener() override {}
};
static_assert(sizeof(CNavMeshGameEventListener) == 0x20, "CNavMeshGameEventListener size");
CNavMeshGameEventListener::CNavMeshGameEventListener() {}

// ---- 5. client.dll:0x18c070 (167 B, panorama::CUIEvent2<unsigned int, CUtlVector<SNotificationSubtype>>) ----
namespace panorama {
class IUIEvent {
public:
    virtual ~IUIEvent() {}
};

template <typename T1, typename T2>
class CUIEvent2 : public IUIEvent {
public:
    uint8_t m_aEventState[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque event fields
    T2 m_Arg2;                   // +0x20

    CUIEvent2();
    ~CUIEvent2() override {}
};
} // namespace panorama

struct SNotificationSubtype {
    uint32_t m_nVal;
};

using UIEventNotifSubtype = panorama::CUIEvent2<uint32_t, CUtlVector<SNotificationSubtype, CUtlMemory<SNotificationSubtype, int>>>;
template class panorama::CUIEvent2<uint32_t, CUtlVector<SNotificationSubtype, CUtlMemory<SNotificationSubtype, int>>>;
static_assert(offsetof(UIEventNotifSubtype, m_Arg2) == 0x20, "m_Arg2");
static_assert(sizeof(UIEventNotifSubtype) == 0x38, "CUIEvent2 size");
template <>
UIEventNotifSubtype::CUIEvent2() {}
