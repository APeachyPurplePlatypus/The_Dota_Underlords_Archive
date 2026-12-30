#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\game\shared\gameeventmanager.cpp`;
//      RTTI (CGameEventManager, CGameEvent, IGameEvent, IBaseInterface);
//      imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z, imp:KERNEL32.dll!GetCurrentThreadId
//
// Shared Source 2 GameEventManager / CGameEvent / CThreadFastMutex header.
// Layout verified against server.dll:0x74a460..0x74db82 and client.dll:0x708fd0..0x70c202.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_fastmutex.h"
#include "tier0_memalloc.h"

// ---- Platform & tier0 imports ----
extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);               // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) void Msg(const char* pMsg, ...);                                  // src: imp:tier0.dll!Msg
__declspec(dllimport) void Warning(const char* pMsg, ...);                              // src: imp:tier0.dll!Warning
}
__declspec(dllimport) void DevMsg(const char* pMsg, ...);                               // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ
__declspec(dllimport) void ConMsg(const char* pMsg, ...);                               // src: imp:tier0.dll!?ConMsg@@YAXPEBDZZ

// ---- Heap-freeing CUtlMemory / CUtlVector / CUtlMap containers (g_pMemAlloc->Free dtor) ----
// src: gameeventmanager.cpp ~CGameEventManager (server.dll:0x74a700, client.dll:0x709270)
template <typename T, typename I = int>
class CUtlMemoryMemAlloc {
public:
    enum { EXTERNAL_FLAGS = 0xC0000000 };

    ~CUtlMemoryMemAlloc() { Purge(); }

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;           // +0x00 src: tier1/utlmemory.h
    int m_nAllocationCount; // +0x08 src: tier1/utlmemory.h
    int m_nGrowSize;        // +0x0c src: tier1/utlmemory.h
};
static_assert(sizeof(CUtlMemoryMemAlloc<int>) == 0x10, "CUtlMemoryMemAlloc size");

template <typename T>
class CUtlVectorMemAlloc { // src: gameeventmanager.cpp ~CGameEventManager m_Listeners / m_EventFileNames
public:
    ~CUtlVectorMemAlloc() { Purge(); }

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory[i]; }
    const T& operator[](int i) const { return m_Memory[i]; }
    T* Base() { return m_Memory.Base(); }
    const T* Base() const { return m_Memory.Base(); }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int m_Size;                       // +0x00 src: tier1/utlvector.h
    CUtlMemoryMemAlloc<T> m_Memory;   // +0x08 src: tier1/utlvector.h
};
static_assert(sizeof(CUtlVectorMemAlloc<void*>) == 0x18, "CUtlVectorMemAlloc size");

class CGameEventDescriptor;

class CGameEventDescriptorVector { // src: gameeventmanager.cpp ~CGameEventManager m_GameEvents (+0x08)
public:
    void RemoveAll(); // src: server.dll:0x76daa0, client.dll:0x7259d0
    ~CGameEventDescriptorVector() { RemoveAll(); }

    int Count() const { return m_Size; }
    CGameEventDescriptor& operator[](int i) { return m_Memory[i]; }
    const CGameEventDescriptor& operator[](int i) const { return m_Memory[i]; }

    int m_Size;                                     // +0x00 src: tier1/utlvector.h
    CUtlMemoryMemAlloc<CGameEventDescriptor> m_Memory; // +0x08 src: tier1/utlvector.h
};
static_assert(sizeof(CGameEventDescriptorVector) == 0x18, "CGameEventDescriptorVector size");

template <typename K, typename T, typename I = int>
class CUtlEventMap { // src: gameeventmanager.cpp m_GameEventsMap (+0xd0, sizeof 0x30)
public:
    struct Node_t {
        K key;   // +0x10 inside TreeNode_t
        T elem;  // +0x18 inside TreeNode_t
    };
    typedef bool (*LessFunc_t)(const K& lhs, const K& rhs);

    struct TreeNode_t {
        I m_Left;    // +0x00
        I m_Right;   // +0x04
        I m_Parent;  // +0x08
        I m_Tag;     // +0x0c
        Node_t m_Data; // +0x10
    };

    void RemoveAll();  // src: server.dll:0x297ee0, client.dll:0x6b0ca0
    void PurgeNodes(); // src: server.dll:0x1f9ec0 (187B, out-of-line CUtlRBTree::Purge)
    ~CUtlEventMap() {
        RemoveAll();
        PurgeNodes();
    }

    static I InvalidIndex() { return static_cast<I>(-1); }
    I Find(const K& key) const {
        I node = m_Root;
        while (node != InvalidIndex()) {
            if (m_LessFunc(key, Key(node)))
                node = m_Elements[node].m_Left;
            else if (m_LessFunc(Key(node), key))
                node = m_Elements[node].m_Right;
            else
                break;
        }
        return node;
    }

    const K& Key(I i) const { return m_Elements[i].m_Data.key; }
    T& Element(I i) { return m_Elements[i].m_Data.elem; }
    const T& Element(I i) const { return m_Elements[i].m_Data.elem; }

    LessFunc_t m_LessFunc;                      // +0x00 (+0xd0 in CGameEventManager)
    CUtlMemoryMemAlloc<TreeNode_t, I> m_Elements; // +0x08 (+0xd8)
    I m_Root;                                   // +0x18 (+0xe8)
    I m_NumElements;                            // +0x1c (+0xec)
    I m_FirstFree;                              // +0x20 (+0xf0)
    I m_LastAlloc;                              // +0x24 (+0xf4)
    TreeNode_t* m_pElements;                    // +0x28 (+0xf8)
};
static_assert(sizeof(CUtlEventMap<const char*, int, int>::TreeNode_t) == 0x20, "CUtlEventMap Node size");
static_assert(sizeof(CUtlEventMap<const char*, int, int>) == 0x30, "CUtlEventMap size");

// ---- CUtlSymbolTableLarge (sizeof == 0x80) ----
// src: gameeventmanager.cpp ~CGameEventManager `lea rcx, [rbx+0x38]; call 0x76b130`
// Not the tier1 CUtlSymbolTable (tier1/utlsymbol.h, destructor server.dll:0xbe8da0, block allocator at +0x48): this
// one has eight more bytes between the handle vector and the allocator (+0x50), the layout of the public Source 2
// CUtlSymbolTableLargeBase (hash table, memory blocks, mutex, block allocator); leg2 / so5 REQUEST.
// guess: name without template arguments. The members below are still the earlier RB-tree-shaped description of
// the same 0x80 bytes (to be replaced by the real ones).
class CUtlSymbolTableLarge {
public:
    ~CUtlSymbolTableLarge(); // src: server.dll:0x76b130 / client.dll:0x71d650 / host.dll:0x1e7270

private:
    CUtlEventMap<uint32_t, uint32_t, int> m_Lookup; // +0x00 (0x30 B) src: tier1/utlsymbol.h
    CUtlVectorMemAlloc<void*> m_StringPools;        // +0x30 (0x18 B) src: tier1/utlsymbol.h
    bool m_bInsensitive;                            // +0x48 src: tier1/utlsymbol.h
    uint16_t m_nNextPool;                           // +0x4a src: guess: tier1/utlsymbol.h
    CUtlEventMap<uint32_t, uint32_t, int> m_Tree2;  // +0x50 (0x30 B) src: server.dll:0x76b130 `add rcx, 0x50; call 0xbed040`
};
static_assert(sizeof(CUtlSymbolTableLarge) == 0x80, "CUtlSymbolTableLarge size");

// ---- KeyValues: canonical declaration in tier1/keyvalues.h (i8, 2026-11-28) ----
#include "tier1/keyvalues.h"

// ---- IBaseInterface / IGameEvent / CGameEvent ----
class IBaseInterface { // src: RTTI (??_7IBaseInterface@@6B@)
public:
    virtual ~IBaseInterface() {}
};

class IGameEvent { // src: RTTI (??_7IGameEvent@@6B@, ??_R0?AVIGameEvent@@@8, 19 vtable slots; client.dll:0xe50b00, server.dll:0xef29e8)
public:
    virtual ~IGameEvent() {}                                                             // slot 0  (+0x00)
    virtual const char* GetName() const = 0;                                             // slot 1  (+0x08)
    virtual int GetID() const = 0;                                                       // slot 2  (+0x10)
    virtual bool IsReliable() const = 0;                                                 // slot 3  (+0x18)
    virtual bool IsLocal() const = 0;                                                    // slot 4  (+0x20)
    virtual bool IsEmpty(const char* keyName = nullptr) const = 0;                       // slot 5  (+0x28)
    virtual bool GetBool(const char* keyName = nullptr, bool defaultValue = false) const = 0; // slot 6 (+0x30)
    virtual int GetInt(const char* keyName = nullptr, int defaultValue = 0) const = 0;   // slot 7  (+0x38)
    virtual uint64_t GetUint64(const char* keyName = nullptr, uint64_t defaultValue = 0) const = 0; // slot 8 (+0x40)
    virtual float GetFloat(const char* keyName = nullptr, float defaultValue = 0.0f) const = 0; // slot 9 (+0x48)
    virtual const char* GetString(const char* keyName = nullptr, const char* defaultValue = "") const = 0; // slot 10 (+0x50)
    virtual void* GetPtr(const char* keyName = nullptr) const = 0;                       // slot 11 (+0x58)
    virtual void SetBool(const char* keyName, bool value) = 0;                           // slot 12 (+0x60)
    virtual void SetInt(const char* keyName, int value) = 0;                             // slot 13 (+0x68)
    virtual void SetUint64(const char* keyName, uint64_t value) = 0;                     // slot 14 (+0x70)
    virtual void SetFloat(const char* keyName, float value) = 0;                         // slot 15 (+0x78)
    virtual void SetString(const char* keyName, const char* value) = 0;                  // slot 16 (+0x80)
    virtual void SetPtr(const char* keyName, void* value) = 0;                           // slot 17 (+0x88)
    virtual void* GetDataKeys() const = 0;                                               // slot 18 (+0x90)
};

class CGameEvent : public IGameEvent { // src: RTTI (??_7CGameEvent@@6B@, ??_R0?AVCGameEvent@@@8, sizeof 0x18)
public:
    inline CGameEvent(CGameEventDescriptor* descriptor, const char* name) { // src: inlined in CreateEvent / DuplicateEvent
        m_pDescriptor = descriptor;
        m_pDataKeys = new KeyValues(name);
#ifdef CLIENT_DLL
        m_pDataKeys->SetInt("splitscreenplayer", 0);
#else
        m_pDataKeys->SetInt("splitscreenplayer", -1);
#endif
    }
    ~CGameEvent() override;                                                              // src: server.dll:0x74a540 (76B)

    const char* GetName() const override;
    int GetID() const override;
    bool IsReliable() const override;
    bool IsLocal() const override;
    bool IsEmpty(const char* keyName = nullptr) const override;
    bool GetBool(const char* keyName = nullptr, bool defaultValue = false) const override; // src: server.dll:0x74a590 (27B)
    int GetInt(const char* keyName = nullptr, int defaultValue = 0) const override;
    uint64_t GetUint64(const char* keyName = nullptr, uint64_t defaultValue = 0) const override;
    float GetFloat(const char* keyName = nullptr, float defaultValue = 0.0f) const override;
    const char* GetString(const char* keyName = nullptr, const char* defaultValue = "") const override; // src: server.dll:0x74a5e0 (30B)
    void* GetPtr(const char* keyName = nullptr) const override;
    void SetBool(const char* keyName, bool value) override;
    void SetInt(const char* keyName, int value) override;
    void SetUint64(const char* keyName, uint64_t value) override;
    void SetFloat(const char* keyName, float value) override;
    void SetString(const char* keyName, const char* value) override;
    void SetPtr(const char* keyName, void* value) override;
    void* GetDataKeys() const override;

    CGameEventDescriptor* m_pDescriptor; // +0x08 src: gameeventmanager.cpp [event+0x08]
    KeyValues* m_pDataKeys;              // +0x10 src: gameeventmanager.cpp [event+0x10]
};
static_assert(sizeof(CGameEvent) == 0x18, "CGameEvent size");

// ---- IGameEventListener2 / CGameEventCallback / CGameEventDescriptor ----
class IGameEventListener2 { // src: gameeventmanager.cpp FireEvent callback [cb->m_pCallback]->vfn+8
public:
    virtual ~IGameEventListener2() {}
    virtual void FireGameEvent(IGameEvent* event) = 0; // slot 1 (+0x08)
};

struct CGameEventCallback { // src: gameeventmanager.cpp RemoveListener `mov edx, 0x10; call delete`
    IGameEventListener2* m_pCallback; // +0x00
    int m_nListenerType;              // +0x08
    int m_nReserved;                  // +0x0c
};
static_assert(sizeof(CGameEventCallback) == 0x10, "CGameEventCallback size");

class CGameEventDescriptor { // src: gameeventmanager.cpp `lea rdx, [rcx+rcx*8]; lea rcx, [rax+rdx*8]` (sizeof 0x48)
public:
    enum EventKeyType_t { // src: gameeventmanager.cpp DebugMsg switch
        TYPE_LOCAL = 0,
        TYPE_STRING = 1,
        TYPE_FLOAT = 2,
        TYPE_LONG = 3,
        TYPE_SHORT = 4,
        TYPE_BYTE = 5,
        TYPE_BOOL = 6,
        TYPE_UINT64 = 7,
    };

    void* m_pOwner;                                      // +0x00 src: guess: gameeventmanager.cpp
    int m_nEventID;                                      // +0x08 src: gameeventmanager.cpp GetEventID [desc+0x08]
    int m_nMapIndex;                                     // +0x0c src: gameeventmanager.cpp GetEventDescriptor [desc+0x0c]
    KeyValues* m_pKeys;                                  // +0x10 src: gameeventmanager.cpp DebugMsg [desc+0x10]
    CUtlVectorMemAlloc<CGameEventCallback*> m_Listeners; // +0x18 src: gameeventmanager.cpp CreateEvent/FireEvent/RemoveListener
    bool m_bLocal;                                       // +0x30 src: gameeventmanager.cpp FireEvent [desc+0x30]
    bool m_bReliable;                                    // +0x31 src: gameeventmanager.cpp str 'reliable'
    const char* m_pszSourceFile;                         // +0x38 src: guess: gameeventmanager.cpp str 'sourcefile'
    void* m_pExtraData;                                  // +0x40 src: guess: gameeventmanager.cpp
};
static_assert(sizeof(CGameEventDescriptor) == 0x48, "CGameEventDescriptor size");
static_assert(offsetof(CGameEventDescriptor, m_nEventID) == 0x08, "m_nEventID offset");
static_assert(offsetof(CGameEventDescriptor, m_nMapIndex) == 0x0c, "m_nMapIndex offset");
static_assert(offsetof(CGameEventDescriptor, m_pKeys) == 0x10, "m_pKeys offset");
static_assert(offsetof(CGameEventDescriptor, m_Listeners) == 0x18, "m_Listeners offset");
static_assert(offsetof(CGameEventDescriptor, m_bLocal) == 0x30, "m_bLocal offset");

// ---- IGameEventManager2 / CGameEventManager ----
class IGameEventManager2 : public IBaseInterface { // src: RTTI CGameEventManager vtable (16 slots)
public:
    virtual ~IGameEventManager2() {}                                                     // slot 0  (+0x00)
    virtual int LoadEventsFromFile(const char* filename, int bSearchAll) = 0; // slot 1 (+0x08); int, not bool: client.dll:0x81af10 passes r8d from a 32-bit register (0, 0, 1, 1)
    virtual void Reset() = 0;                                                            // slot 2  (+0x10)
    virtual int AddListener(IGameEventListener2* listener, const char* name, bool bServerSide) = 0; // slot 3 (+0x18); returns int in this build (server.dll:0x74cf10 sets eax, w205 note server.dll-0x74c580.md)
    virtual bool FindListener(IGameEventListener2* listener, const char* name) = 0;      // slot 4  (+0x20)
    virtual void RemoveListener(IGameEventListener2* listener) = 0;                      // slot 5  (+0x28)
    virtual IGameEvent* CreateEvent(const char* name, bool bForce = false, int* pCookie = nullptr) = 0; // slot 6 (+0x30)
    virtual bool FireEvent(IGameEvent* event, bool bDontBroadcast = false) = 0;          // slot 7  (+0x38)
    virtual bool FireEventClientSide(IGameEvent* event) = 0;                             // slot 8  (+0x40)
    virtual IGameEvent* DuplicateEvent(IGameEvent* event) = 0;                           // slot 9  (+0x48)
    virtual void FreeEvent(IGameEvent* event) = 0;                                       // slot 10 (+0x50)
    virtual bool SerializeEvent(IGameEvent* event, void* pMsg) = 0;                      // slot 11 (+0x58)
    virtual IGameEvent* UnserializeEvent(const void* pMsg) = 0;                          // slot 12 (+0x60)
    virtual int GetEventID(const char* name) = 0;                                        // slot 13 (+0x68)
    virtual bool AddListenerGlobal(IGameEventListener2* listener, bool bServerSide) = 0; // slot 14 (+0x70)
    virtual bool HasEvent(const char* name) = 0;                                         // slot 15 (+0x78)
};

class CGameEventManager : public IGameEventManager2 { // src: RTTI (??_7CGameEventManager@@6B@, sizeof 0x118)
public:
    ~CGameEventManager() override;

    int LoadEventsFromFile(const char* filename, int bSearchAll) override;
    void Reset() override;
    int AddListener(IGameEventListener2* listener, const char* name, bool bServerSide) override; // server.dll:0x74cf10 (409 B)
    bool FindListener(IGameEventListener2* listener, const char* name) override;
    void RemoveListener(IGameEventListener2* listener) override;
    IGameEvent* CreateEvent(const char* name, bool bForce = false, int* pCookie = nullptr) override;
    bool FireEvent(IGameEvent* event, bool bDontBroadcast = false) override;
    bool FireEventClientSide(IGameEvent* event) override;
    IGameEvent* DuplicateEvent(IGameEvent* event) override;
    void FreeEvent(IGameEvent* event) override;
    bool SerializeEvent(IGameEvent* event, void* pMsg) override;
    IGameEvent* UnserializeEvent(const void* pMsg) override;
    int GetEventID(const char* name) override;
    bool AddListenerGlobal(IGameEventListener2* listener, bool bServerSide) override;
    bool HasEvent(const char* name) override;

    enum { SERVERSIDE = 0, CLIENTSIDE = 1 }; // src: public SDK igameevents.h listener types (0x74cf10 passes bServerSide ^ 1)
    int AddListener(IGameEventListener2* listener, CGameEventDescriptor* descriptor, int nListenerType); // src: server.dll:0x74d0b0
    bool ParseEventList(const class CMsgSource1LegacyGameEventList& message); // src: guess - client.dll:0x709760, gameeventmanager.cpp line 347
    CGameEventDescriptor* GetEventDescriptor(const char* name, int* pCookie);            // src: server.dll:0x74d900, client.dll:0x70bf80 (287B)
    void DebugMsg(IGameEvent* event);                                                    // src: server.dll:0x74ba10, client.dll:0x70a090 (315B)
    void DebugMsg(IGameEvent* event, class CUtlString& out);                             // src: server.dll:0x74bb50, client.dll:0x70a1d0 (488B x2, 7ch); guess: name

    CGameEventDescriptorVector m_GameEvents;             // +0x08 src: gameeventmanager.cpp
    CUtlVectorMemAlloc<CGameEventCallback*> m_Listeners; // +0x20 src: gameeventmanager.cpp
    CUtlSymbolTableLarge m_EventFiles;                      // +0x38 src: gameeventmanager.cpp
    CUtlVectorMemAlloc<uint16_t> m_EventFileNames;       // +0xb8 src: gameeventmanager.cpp
    CUtlEventMap<const char*, int, int> m_GameEventsMap; // +0xd0 src: gameeventmanager.cpp
    CThreadFastMutex m_Mutex;                            // +0x100 src: gameeventmanager.cpp
    bool m_bClientListenersChanged;                      // +0x110 src: gameeventmanager.cpp RemoveListener
};
static_assert(sizeof(CGameEventManager) == 0x118, "CGameEventManager size");
static_assert(offsetof(CGameEventManager, m_GameEvents) == 0x08, "m_GameEvents offset");
static_assert(offsetof(CGameEventManager, m_Listeners) == 0x20, "m_Listeners offset");
static_assert(offsetof(CGameEventManager, m_EventFiles) == 0x38, "m_EventFiles offset");
static_assert(offsetof(CGameEventManager, m_EventFileNames) == 0xb8, "m_EventFileNames offset");
static_assert(offsetof(CGameEventManager, m_GameEventsMap) == 0xd0, "m_GameEventsMap offset");
static_assert(offsetof(CGameEventManager, m_Mutex) == 0x100, "m_Mutex offset");
static_assert(offsetof(CGameEventManager, m_bClientListenersChanged) == 0x110, "m_bClientListenersChanged offset");

extern CGameEventManager* g_pGameEventManager; // src: server.dll:0x12b3870, client.dll:0x116b130
