#pragma once
// src: RTTI (.?AVCGameClientExports@@ in client.dll:0x6a93d0)
// Canonical Source 2 CGameClientExports header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>
#include "appframework/iappsystem.h"
#include "tier1/tier1_appinterfaces.h"

// src: guess - connection helpers paired with the disconnect sequence below.
void ConnectTier1Libraries(CreateInterfaceFn* factories, int count); // client.dll:0xc063a0
void ConnectSchemaModuleBase(CreateInterfaceFn* factories, int count); // client.dll:0xc22b70
void ConnectGameInterfaces(CreateInterfaceFn* factories, int count, int type); // client.dll:0xa898c0

extern void GameClientExports_BaseDisconnect(void* pSelf);              // src: client.dll:0xa89c30
extern void GameClientExports_DisconnectConVars(void* pTag, int32_t n); // src: client.dll:0xc22c00
extern void GameClientExports_DisconnectSchemaModule();                 // src: client.dll:0xc22bb0
extern void GameClientExports_DisconnectTier1();                        // src: client.dll:0xc063b0

class CGameClientExports {
public:
    virtual ~CGameClientExports() {}
    int32_t m_nConVarTag;      // +0x08
    uint32_t m_nPad0C;         // +0x0c
    void* m_pConVarList;       // +0x10
    uint64_t m_nReserved18;    // +0x18
    int32_t m_nSchemaRefCount; // +0x20

    bool ConnectTier1(CreateInterfaceFn factory) {
        ConnectTier1Libraries(&factory, 1);
        return true;
    }
    bool ConnectSchema(CreateInterfaceFn factory) {
        if (!ConnectTier1(factory))
            return false;
        ConnectSchemaModuleBase(&factory, 1);
        ++m_nSchemaRefCount;
        return true;
    }
    bool Connect(CreateInterfaceFn factory); // src: client.dll:0x6a9410
    void ReconnectSchema(CreateInterfaceFn factory, const char* interfaceName) {
        ReconnectInterfaces(factory, interfaceName);
        ConnectSchemaModuleBase(&factory, 1);
        ++m_nSchemaRefCount;
    }
    void Reconnect(CreateInterfaceFn factory, const char* interfaceName); // src: client.dll:0x6a9370
    void Disconnect(); // src: client.dll:0x6a93d0
    // names: public SDK IGameClientExports
    void OnGameUIActivated(); // src: client.dll:0x818a40 (slot 14)
    void OnGameUIHidden();    // src: client.dll:0x818a80 (slot 15)
};
static_assert(offsetof(CGameClientExports, m_nConVarTag) == 0x08, "m_nConVarTag");
static_assert(offsetof(CGameClientExports, m_pConVarList) == 0x10, "m_pConVarList");
static_assert(offsetof(CGameClientExports, m_nSchemaRefCount) == 0x20, "m_nSchemaRefCount");
