#pragma once
// src: imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      str "Entity I/O attempted to invoke unknown global script function \"%s\"!\n",
//          "Entity I/O attempted to invoke unknown private script function \"%s\" on entity \"%s\"!\n",
//          "Entity I/O attempted to invoke unknown private or global script function \"%s\" on entity \"%s\"!\n";
//      verified against server.dll:0xb19140, 0xb191f0, 0xb192b0, 0xb15b40, 0xb15390,
//                       0xb15bd0, 0xb1a310, 0xb18510, 0xb18d20, 0xb2d130, 0xbfc990 &
//                       client.dll:0xa68240, 0xa682f0, 0xa683b0, 0xa6a580,
//                       0xa6acd0, 0xa69410, 0xa67610, 0xa67e20, 0xa5a9b0, 0xc20970.
// Standalone Source 2 paired Entity I/O script dispatch, CEntityIdentity data-object & work-node helpers header
// (reads frozen entity_common.h and tier1_kv_bitbuf_p22.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/tier1_kv_bitbuf_p22.h"

// ---------------------------------------------------------------------------
// 1. CEntityScriptIO (server:0xb19140, 0xb191f0, 0xb192b0, 0xb1a310, 0xb18510, 0xb18d20 /
//                     client:0xa68240, 0xa682f0, 0xa683b0, 0xa69410, 0xa67610, 0xa67e20)
// ---------------------------------------------------------------------------
class IScriptVMRelease {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void ReleaseValue(void* hValue) = 0; // slot 17 (+0x88)
};

extern IScriptVMRelease* g_pEntityScriptVM; // src: server:0x125e668
extern int g_nEntityIOLogChannel;           // src: server:0x1253a4c

struct CEntityScriptCallArgs {
    const char* m_pszFuncName;            // +0x00
    void* m_hScope;                       // +0x08
    void* m_hArgTable;                    // +0x10
    CKeyValuesDeleteOps* m_pKeyValues;    // +0x18
    char m_szScratch[0x100];              // +0x20..+0x120
};
static_assert(offsetof(CEntityScriptCallArgs, m_hScope) == 0x08, "CEntityScriptCallArgs::m_hScope");
static_assert(offsetof(CEntityScriptCallArgs, m_hArgTable) == 0x10, "CEntityScriptCallArgs::m_hArgTable");
static_assert(offsetof(CEntityScriptCallArgs, m_pKeyValues) == 0x18, "CEntityScriptCallArgs::m_pKeyValues");
static_assert(sizeof(CEntityScriptCallArgs) == 0x120, "CEntityScriptCallArgs size");

struct CEntityScriptHostBlock {
    void* m_pOwner;      // +0x00
    void* m_pManager;    // +0x08
    uint64_t m_Handles;  // +0x10
};
static_assert(offsetof(CEntityScriptHostBlock, m_Handles) == 0x10, "CEntityScriptHostBlock::m_Handles");

extern uint8_t g_EntityScriptRegistry;        // src: server:0x1253a90
extern CEntityScriptHostBlock* g_pEntityScriptHost; // src: server:0x12538a0

class CEntityScriptIO : public CEntityInstance {
public:
    void ParseScriptInput(const void* pInput, bool bAllowArgs, CEntityScriptCallArgs* pOut); // src: server:0xb197a0
    bool InvokeScriptFunction(int32_t eScopeMode, const char* pszFunc, void* pUnused, void* hScope); // src: server:0xb17fa0
    static const char* GetIdentityDebugName(const CEntityIdentity* pIdent); // src: server:0xb155d0

    void InvokeGlobalScript(const void* pInput);          // 174 B x2
    void InvokePrivateScript(const void* pInput);         // 186 B x2
    void InvokePrivateOrGlobalScript(const void* pInput); // 202 B x2
    uint64_t EnsureScriptInstance();                      // 63 B x2
    void AttachScriptInstance(void* pArg);                // 41 B x2
    void* QueryScriptHandle(void* pOut);                  // 38 B x2
};
static_assert(sizeof(CEntityScriptIO) == sizeof(CEntityInstance), "CEntityScriptIO size");

extern uint64_t CreateEntityScriptInstance(void* pReg, CEntityScriptIO* pEnt, void* pArg); // src: server:0xb3c4b0
extern void QueryIdentityHandle(uint64_t* pHandles, void* pOut, CEntityIdentity* pIdent);  // src: server:0xb18c00

// ---------------------------------------------------------------------------
// 2. CEntityIdentityLinkOps (inherits frozen CEntityIdentity read-only;
//    server:0xb15b40, 0xb15390, 0xb15bd0 / client:0xa6a580, 0xa6acd0)
// ---------------------------------------------------------------------------
class IEntityLinkCallback {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual int32_t OnLinked(CEntityIdentity* pIdent, const void* pTag) = 0; // slot 4 (+0x20)
};

extern void* g_pEntitySystemLinkOwner;                                              // src: server:0x12538a0
extern uint8_t g_EntityLinkNotifyTag;                                               // src: server:0x11164a8
extern void RegisterEntityIdentityLink(void* pSys, CEntityIdentity* pIdent);        // src: server:0xb2c9c0
extern void OnEntityDataObjectCleared(void* pSys, int32_t nBit, CBaseEntity* pEnt); // src: server:0xb243d0
extern void AllocEntityNameSymbol(void* pSys, CUtlSymbolLarge* pOut, const char* pszName); // src: server:0xb1fe70

class CEntityIdentityLinkOps : public CEntityIdentity {
public:
    void NotifyNameChanged(const CUtlSymbolLarge* pName, bool bNotify); // src: server:0xb15c10
    int32_t LinkAndNotify(IEntityLinkCallback* pCallback);              // 105 B
    void ClearDataObjectType(int32_t nFlagBit);                         // 58 B x2
    void SetEntityName(const char* pszName);                            // 61 B x2
};
static_assert(sizeof(CEntityIdentityLinkOps) == sizeof(CEntityIdentity), "CEntityIdentityLinkOps size");

// ---------------------------------------------------------------------------
// 3. Entity work node enqueue & global allocator singleton
//    (server:0xb2d130, 0xbfc990 / client:0xa5a9b0, 0xc20970)
// ---------------------------------------------------------------------------
struct CEntityWorkNode {
    CEntityWorkNode* m_pNext; // +0x00
    void* m_pTarget;          // +0x08
};
static_assert(offsetof(CEntityWorkNode, m_pTarget) == 0x08, "CEntityWorkNode::m_pTarget");

extern uint8_t g_EntityWorkPool;                                              // src: server:0x125b450
extern uint8_t g_EntityWorkQueue;                                             // src: server:0x12538a0
extern CEntityWorkNode* AllocEntityWorkNode(void* pPool);                     // src: server:0xbed560
extern void PushEntityWorkNode(void* pQueue, CEntityWorkNode* pNode);         // src: server:0x781b30
void EnqueueEntityWorkNode(void* pTarget);                                    // 45 B x2

extern void* CreateGlobalSingletonImpl(void* pDescriptor); // src: server:0xa87a40
extern void* g_pGlobalSingletonInstance;                   // src: server:0x125ba08
extern uint8_t g_GlobalSingletonDescriptor;                // src: server:0xbfc9b0
void InitGlobalAllocatorSingleton();                       // 28 B x2
