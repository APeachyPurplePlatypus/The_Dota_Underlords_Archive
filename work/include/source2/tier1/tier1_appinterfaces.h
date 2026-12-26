#pragma once
// src: src/game/gameinterfaces/gameinterfaces.cpp & src/interfaces/interfaces.cpp
// Reconstructed Source 2 Tier1 header: tier1_appinterfaces.h (3-DLL shared app interface registration/reconnect).

#include <stddef.h>
#include <stdint.h>

#ifndef V_ARRAYSIZE
#define V_ARRAYSIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
#endif

typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

class IGameInterfaceRegistry {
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
    virtual void RegisterTypeA(void* pArg1, void* pArg2) = 0;                // +0x58 (slot 11)
    virtual void UnregisterTypeA(void* pArg1, void* pArg2) = 0;              // +0x60 (slot 12)
    virtual void RegisterTypeB(void* pArg1, void* pArg2, void* pArg3) = 0;   // +0x68 (slot 13)
    virtual void UnregisterTypeB(void* pArg1, void* pArg2, void* pArg3) = 0; // +0x70 (slot 14)
};

struct GameInterfaceRegNodeB_t {
    GameInterfaceRegNodeB_t* m_pNext; // +0x00
    void* m_pArg1;                    // +0x08
    void* m_pArg2;                    // +0x10
    void* m_pArg3;                    // +0x18
};

struct GameInterfaceRegNodeA_t {
    GameInterfaceRegNodeA_t* m_pNext; // +0x00
    void* m_pArg2;                    // +0x08
    void* m_pArg1;                    // +0x10
};

class IAppInitItem {
public:
    virtual int Init() = 0;
    IAppInitItem* m_pNext; // +0x08
    int m_nPriority;       // +0x10
    int m_nOrder;          // +0x14
};
static_assert(offsetof(IAppInitItem, m_nOrder) == 0x14, "IAppInitItem::m_nOrder offset");

struct InterfaceRegEntry_t {
    const char* m_pszName; // +0x00
    void** m_ppGlobal;     // +0x08
};
static_assert(sizeof(InterfaceRegEntry_t) == 0x10, "InterfaceRegEntry_t size");

struct GameInterfaceRegEntry_t {
    const char* m_pszName; // +0x00
    void** m_ppGlobal;     // +0x08
    int m_nModeMask;       // +0x10
};
static_assert(sizeof(GameInterfaceRegEntry_t) == 0x18, "GameInterfaceRegEntry_t size");

struct GameInterfaceAlias_t {
    void** m_ppShared; // +0x00
    void** m_ppMode1;  // +0x08
    void** m_ppMode2;  // +0x10
};
static_assert(sizeof(GameInterfaceAlias_t) == 0x18, "GameInterfaceAlias_t size");

struct ConnectedInterfaceEntry_t {
    void** m_ppGlobal;        // +0x00
    int m_nConnectGeneration; // +0x08
};
static_assert(sizeof(ConnectedInterfaceEntry_t) == 0x10, "ConnectedInterfaceEntry_t size");

extern "C" {
__declspec(dllimport) void V_qsort_s(void* pBase, size_t nNum, size_t nWidth, int (*pfnCompare)(void*, const void*, const void*), void* pContext); // src: imp:tier0.dll!V_qsort_s
}

extern IGameInterfaceRegistry* g_pGameInterfaceRegistry;      // src: host.dll:0x3a8018
extern GameInterfaceRegNodeB_t* g_pGameInterfaceNodeB;        // src: host.dll:0x3a7b40
extern GameInterfaceRegNodeA_t* g_pGameInterfaceNodeA;        // src: host.dll:0x3a7b50
extern IAppInitItem* g_pAppInitList;                          // src: host.dll:0x3a80c8
extern int g_nAppInitCount;                                   // src: host.dll:0x3a80d0
extern const InterfaceRegEntry_t s_InterfaceRegs[0x87];       // src: host.dll:0x2e1e50
extern GameInterfaceRegEntry_t s_GameInterfaceRegs[9];        // src: host.dll:0x396220
extern GameInterfaceAlias_t s_GameInterfaceAliases[2];        // src: host.dll:0x3962f8

int CompareAppInitItems(void* pCtx, const void* a, const void* b); // src: host.dll:0x27bf70
void RunSortedAppInitList();                                       // src: host.dll:0x27be30
void RegisterAllGameInterfaceNodesB();                             // src: host.dll:0x27b630
void UnregisterAllGameInterfaceNodesB();                           // src: host.dll:0x27b680
void RegisterAllGameInterfaceNodesA();                             // src: host.dll:0x27b6d0
void UnregisterAllGameInterfaceNodesA();                           // src: host.dll:0x27b720
void ReconnectGameInterface(CreateInterfaceFn factory, const char* pszInterfaceName, int nMode); // src: host.dll:0x27bba0
void ReconnectInterfaces(CreateInterfaceFn factory, const char* pszInterfaceName);               // src: host.dll:0x27c230
