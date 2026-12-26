#pragma once
// src: RTTI (.?AVCPropHMDAvatar@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPropHMDAvatar 0x890 [4 fields], base CBasePropServer 0x7e0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPropHMDAvatar header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_prop_vr_tracked_object.h"
#include "vscript/hscript.h"

struct CHmdPhysicsCallback {
    void* m_pTargetHandle; // +0x00
    void* m_pfnCallback;   // +0x08
};
static_assert(sizeof(CHmdPhysicsCallback) == 0x10, "CHmdPhysicsCallback size");

class IHmdPhysicsWorld {
public:
    virtual void Pw0();  virtual void Pw1();  virtual void Pw2();  virtual void Pw3();
    virtual void Pw4();  virtual void Pw5();  virtual void Pw6();  virtual void Pw7();
    virtual void Pw8();  virtual void Pw9();  virtual void Pw10(); virtual void Pw11();
    virtual void Pw12(); virtual void Pw13(); virtual void Pw14(); virtual void Pw15();
    virtual void Pw16(); virtual void Pw17(); virtual void Pw18(); virtual void Pw19();
    virtual void Pw20(); virtual void Pw21(); virtual void Pw22(); virtual void Pw23();
    virtual void Pw24(); virtual void Pw25(); virtual void Pw26(); virtual void Pw27();
    virtual void Pw28(); virtual void Pw29(); virtual void Pw30(); virtual void Pw31();
    virtual void Pw32(); virtual void Pw33(); virtual void Pw34(); virtual void Pw35();
    virtual void Pw36(); virtual void Pw37(); virtual void Pw38(); virtual void Pw39();
    virtual void Pw40(); virtual void Pw41(); virtual void Pw42(); virtual void Pw43();
    virtual void Pw44(); virtual void Pw45(); virtual void Pw46(); virtual void Pw47();
    virtual void Pw48(); virtual void Pw49(); virtual void Pw50(); virtual void Pw51();
    virtual void Pw52(); virtual void Pw53(); virtual void Pw54(); virtual void Pw55();
    virtual void Pw56(); virtual void Pw57(); virtual void Pw58(); virtual void Pw59();
    virtual void Pw60(); virtual void Pw61(); virtual void Pw62();
    virtual void AddPreSimCallback(const CHmdPhysicsCallback& cb);  // slot 63 (+0x1f8)
    virtual void Pw64();
    virtual void AddPostSimCallback(const CHmdPhysicsCallback& cb); // slot 65 (+0x208)
};

struct CHmdPhysicsWorldHandle {
    void* m_pReserved00;      // +0x00
    IHmdPhysicsWorld* m_pWorld; // +0x08
};

struct CHmdPhysicsSystem {
    CHmdPhysicsWorldHandle* GetWorld(uint32_t nWorldGroupId, uint32_t nFlagsHigh); // src: server.dll:0x3f7e90
};

extern void* g_pHmdEntitySystem;                 // src: server.dll:0x12538a0
extern CHmdPhysicsSystem* g_pHmdPhysicsSystem;   // src: server.dll:0x125e688

void Server_HmdGlowDestroy(void* pGlowProp, bool bFlag);                   // src: server.dll:0x865140
void Server_HmdBaseUpdateOnRemove(CBaseEntity* pSelf);                     // src: server.dll:0x7d5ab0
void Server_HmdRemoveEntity(void* pSys, CBaseEntity* pEnt);                // src: server.dll:0xb2b7e0
void Server_HmdBaseActivate(CBaseEntity* pSelf);                           // src: server.dll:0x703fa0
void* Server_HmdGetCallbackHandle(CBaseEntity* pSelf);                     // src: server.dll:0x0a21b0
void Server_HmdPreSimCallback();                                           // src: server.dll:0x921a90
void Server_HmdPostSimCallback();                                          // src: server.dll:0x921aa0

// ---- CPropHMDAvatar (schema server.dll.json: sizeof 0x890, 4 fields, base CPropVRTrackedObject 0x868) ----
// src: RTTI class hierarchy (work/cal/m1/rtti.py server.dll CPropHMDAvatar): single direct base CPropVRTrackedObject
//      (CBaseAnimating + IVRFlyListener + IFakeVRMoveListener, 0x868); the schema names the same base
class CPropVRHand;
class CPointWorldText;

class CPropHMDAvatar : public CPropVRTrackedObject {
public:
    uint32_t GetHierarchyTransmitFlagsImpl(); // server.dll:0x90abf0 (114 B)
    void UpdateOnRemove();                    // server.dll:0x916930 (166 B)
    void ActivatePhysicsCallbacks();          // server.dll:0x920d00 (150 B)
    HSCRIPT ScriptGetVRHand(int nHandID);     // server.dll:0x9169f0: script instance of m_hVRControllers[nHandID]; src: #func string "ScriptGetVRHand" bound by the class description builder server.dll:0x916fb0

    CSchemaClassBinding* Schema_DynamicBinding() override;                 // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x916d10 (op 0)

    // The two slot arrays are registered as fixed arrays of a 4-byte builtin (type id 7) and are not touched by the
    // inline constructor; the hand and caption handles are CHandle<> (constructed invalid).
    int32_t m_hLiteralControllerSlots[2];          // +0x868
    int32_t m_hLogicalControllerSlots[2];          // +0x870
    CHandle<CPropVRHand> m_hVRControllers[4];      // +0x878
    CHandle<CPointWorldText> m_hCloseCaption;      // +0x888
};
static_assert(offsetof(CPropHMDAvatar, m_hLiteralControllerSlots) == 0x868, "CPropHMDAvatar::m_hLiteralControllerSlots");
static_assert(offsetof(CPropHMDAvatar, m_hVRControllers) == 0x878, "CPropHMDAvatar::m_hVRControllers");
static_assert(offsetof(CPropHMDAvatar, m_hCloseCaption) == 0x888, "CPropHMDAvatar::m_hCloseCaption");
static_assert(sizeof(CPropHMDAvatar) == 0x890, "CPropHMDAvatar size");
