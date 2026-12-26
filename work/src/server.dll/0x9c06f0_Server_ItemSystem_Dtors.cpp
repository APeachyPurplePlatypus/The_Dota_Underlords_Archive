// src: RTTI (.?AVCDACItemSystem@@, .?AVCEconItemSystem@@, .?AVCDACItemSchema@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@)
//      server.dll:0x9c06f0 (CDACItemSystem::??_G, 220 B, sizeof 0x710)
//      server.dll:0x9c07d0 (CEconItemSystem::??_G, 151 B, sizeof 0x700)
// Server counterpart of client_r45_batch4_dtors.cpp (client.dll:0x918ca0 / 0x918d80; server CDACItemSchema is 0x30 B smaller).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2Minimal {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void RemoveListener(IGameEventListener2* pListener); // slot 5 (+0x28)
};

extern IGameEventManager2Minimal* g_pGameEventManager2; // src: server.dll:0x12b3870

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2) {
                g_pGameEventManager2->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
    bool m_bRegisteredForEvents; // +0x08
};

struct SchemaSubPartB {
    ~SchemaSubPartB();        // src: server.dll:0x1dd410
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque schema subobject
};

class CDACItemSchemaBase {
public:
    ~CDACItemSchemaBase(); // src: server.dll:0x2981c0
    virtual void v00() {}
    virtual void v01() {} virtual void v02() {} virtual void v03() {} virtual void v04() {}
    virtual void v05() {} virtual void v06() {} virtual void v07() {} virtual void v08() {}
    virtual void v09() {} virtual void v10() {} virtual void v11() {} virtual void v12() {}
    virtual void v13() {} virtual void v14() {} virtual void v15() {} virtual void v16() {}
    virtual void v17() {} virtual void v18() {} virtual void v19() {} virtual void v20() {}
    virtual void v21() {} virtual void v22() {} virtual void v23() {} virtual void v24() {}
    virtual void v25() {} virtual void v26() {} virtual void v27() {} virtual void v28() {}
    virtual void v29() {} virtual void v30() {} virtual void v31() {} virtual void v32() {}
    virtual void v33() {} virtual void v34() {} virtual void v35() {} virtual void v36() {}
    virtual void v37() {} virtual void v38() {} virtual void v39() {} virtual void v40() {}
    virtual void v41() {} virtual void v42() {} virtual void v43() {} virtual void v44() {}
    virtual void v45() {} virtual void v46() {} virtual void v47() {} virtual void v48() {}
    virtual void v49() {} virtual void v50() {} virtual void v51() {} virtual void v52() {}
    virtual void v53() {} virtual void v54() {} virtual void v55() {} virtual void v56() {}
    virtual void v57() {} virtual void v58() {} virtual void v59() {} virtual void v60() {}
    virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void DestroyDefaultItemDef(void* pDef) { (void)pDef; } // slot 64 (+0x200)
};

class CDACItemSchema : public CDACItemSchemaBase {
public:
    void CleanupBeforeBase(); // src: server.dll:0x9af270
    void CleanupMid();        // src: server.dll:0x296db0
    void DestroyDefaultItemDef(void* pDef) override;

    void ClearDefaultDef() {
        if (m_pDefaultItemDefinition) {
            this->DestroyDefaultItemDef(m_pDefaultItemDefinition);
            m_pDefaultItemDefinition = nullptr;
        }
    }

    ~CDACItemSchema() {
        ClearDefaultDef();
        CleanupMid();
    }

    uint8_t m_Opaque08[0x188];      // +0x08..+0x190 // RULE-EXCEPTION: filler-member, opaque schema body
    void* m_pDefaultItemDefinition; // +0x190
    uint8_t m_Opaque198[0x4f8];     // +0x198..+0x690 // RULE-EXCEPTION: filler-member, opaque schema body
    SchemaSubPartB m_SubB;          // +0x690 (0x1dd410)
    uint8_t m_Opaque6a0[0x58];      // +0x6a0..+0x6f8 // RULE-EXCEPTION: filler-member, opaque schema tail
};
static_assert(offsetof(CDACItemSchema, m_pDefaultItemDefinition) == 0x190, "m_pDefaultItemDefinition");
static_assert(offsetof(CDACItemSchema, m_SubB) == 0x690, "m_SubB");
static_assert(sizeof(CDACItemSchema) == 0x6f8, "CDACItemSchema size");

class CEconItemSystem {
public:
    CEconItemSystem();
    virtual ~CEconItemSystem() {
        m_Schema.CleanupBeforeBase();
    }
    CDACItemSchema m_Schema; // +0x08
};
static_assert(sizeof(CEconItemSystem) == 0x700, "CEconItemSystem size");

CEconItemSystem::CEconItemSystem() {}

class CDACItemSystem : public CEconItemSystem {
public:
    CDACItemSystem();
    virtual ~CDACItemSystem() = default;
    CGameEventListener m_EventListener; // +0x700
};
static_assert(offsetof(CDACItemSystem, m_EventListener) == 0x700, "m_EventListener");
static_assert(sizeof(CDACItemSystem) == 0x710, "CDACItemSystem size");

CDACItemSystem::CDACItemSystem() {}
