// src: RTTI (CTriggerCallback)
#include <cstdint>

struct CBaseEntity_982320;
extern void BaseTrigger_StartTouch_9700d0(void* pSelf, CBaseEntity_982320* pOther);

struct IPhysicsObject_982320 {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void Slot60() {}
    virtual void Slot61() {}
    virtual void Slot62() {}
    virtual void Slot63() {}
    virtual void Slot64() {}
    virtual void Slot65() {}
    virtual void Slot66() {}
    virtual void Slot67() {}
    virtual void Slot68() {}
    virtual void Slot69() {}
    virtual void Slot70() {}
    virtual void Slot71() {}
    virtual void Slot72() {}
    virtual void Slot73() {}
    virtual void Slot74() {}
    virtual void Slot75() {}
    virtual void Slot76() {}
    virtual void Slot77() {}
    virtual void Slot78() {}
    virtual void Slot79() {}
    virtual void Slot80() {}
    virtual void Slot81() {}
    virtual void Slot82() {}
    virtual void Slot83() {}
    virtual void Slot84() {}
    virtual void Slot85() {}
    virtual void Slot86() {}
    virtual void Slot87() {}
    virtual void Slot88() {}
    virtual void Slot89() {}
    virtual void Slot90() {}
    virtual void Slot91() {}
    virtual void Slot92() {}
    virtual void Slot93() {}
    virtual void Slot94() {}
    virtual void Slot95() {}
    virtual void Slot96() {}
    virtual void Slot97() {}
    virtual void Slot98() {}
    virtual void Slot99() {}
    virtual void Slot100() {}
    virtual void Slot101() {}
    virtual void Slot102() {}
    virtual void Slot103() {}
    virtual void Slot104() {}
    virtual void Slot105() {}
    virtual void Slot106() {}
    virtual void Slot107() {}
    virtual void Slot108() {}
    virtual void Slot109() {}
    virtual void Slot110() {}
    virtual void Slot111() {}
    virtual void Slot112() {}
    virtual void Slot113() {}
    virtual void Slot114() {}
    virtual void Slot115() {}
    virtual void Slot116() {}
    virtual void Slot117() {}
    virtual void Slot118() {}
    virtual void Slot119() {}
    virtual void Slot120() {}
    virtual void Slot121() {}
    virtual void Slot122() {}
    virtual void Slot123() {}
    virtual void Slot124() {}
    virtual void Slot125() {}
    virtual void Slot126() {}
    virtual void Slot127() {}
    virtual void Slot128() {}
    virtual void Slot129() {}
    virtual void Slot130() {}
    virtual void Slot131() {}
    virtual void Slot132() {}
    virtual void Slot133() {}
    virtual void Slot134() {}
    virtual void Slot135() {}
    virtual uint32_t GetGameFlags() { return 0; }
};

struct CPhysicsList_982320 {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual int32_t GetCount() { return 0; }
    virtual void Slot13() {}
    virtual IPhysicsObject_982320* GetObject(int32_t nIndex) { return nullptr; }
};

struct CBodyComponent_982320 {
    uint8_t m_aPrefix[0x250];
    CPhysicsList_982320* m_pPhysics;
};

struct CBodyOwner_982320 {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual CBodyComponent_982320* GetBodyComponent() { return nullptr; }
};

struct CSceneNode_982320 {
    void* m_pSelf;
    CBodyOwner_982320* m_pOwner;
};

struct CBaseEntity_982320 {
    uint8_t m_aPrefix[0x38];
    CSceneNode_982320* m_pSceneNode;

    IPhysicsObject_982320* GetPrimaryPhysicsObject() const {
        if (!m_pSceneNode) {
            return nullptr;
        }
        CBodyComponent_982320* pBody = m_pSceneNode->m_pOwner->GetBodyComponent();
        if (!pBody) {
            return nullptr;
        }
        CPhysicsList_982320* pPhys = pBody->m_pPhysics;
        if (!pPhys || pPhys->GetCount() <= 0) {
            return nullptr;
        }
        return pPhys->GetObject(0);
    }
};

struct CScriptScope_982320 {
    uint8_t m_aPrefix[0x40];
    void* m_pTarget;
};

struct CEntityIdentity_982320 {
    uint8_t m_aPrefix[0x48];
    CScriptScope_982320* m_pScope;
};

using TriggerTouchFn_982320 = void (*)(void* pTarget, CBaseEntity_982320* pOther);

struct CTriggerCallback {
    virtual void Slot000() {}
    virtual void Slot001() {}
    virtual void Slot002() {}
    virtual void Slot003() {}
    virtual void Slot004() {}
    virtual void Slot005() {}
    virtual void Slot006() {}
    virtual void Slot007() {}
    virtual void Slot008() {}
    virtual void Slot009() {}
    virtual void Slot010() {}
    virtual void Slot011() {}
    virtual void Slot012() {}
    virtual void Slot013() {}
    virtual void Slot014() {}
    virtual void Slot015() {}
    virtual void Slot016() {}
    virtual void Slot017() {}
    virtual void Slot018() {}
    virtual void Slot019() {}
    virtual void Slot020() {}
    virtual void Slot021() {}
    virtual void Slot022() {}
    virtual void Slot023() {}
    virtual void Slot024() {}
    virtual void Slot025() {}
    virtual void Slot026() {}
    virtual void Slot027() {}
    virtual void Slot028() {}
    virtual void Slot029() {}
    virtual void Slot030() {}
    virtual void Slot031() {}
    virtual void Slot032() {}
    virtual void Slot033() {}
    virtual void Slot034() {}
    virtual void Slot035() {}
    virtual void Slot036() {}
    virtual void Slot037() {}
    virtual void Slot038() {}
    virtual void Slot039() {}
    virtual void Slot040() {}
    virtual void Slot041() {}
    virtual void Slot042() {}
    virtual void Slot043() {}
    virtual void Slot044() {}
    virtual void Slot045() {}
    virtual void Slot046() {}
    virtual void Slot047() {}
    virtual void Slot048() {}
    virtual void Slot049() {}
    virtual void Slot050() {}
    virtual void Slot051() {}
    virtual void Slot052() {}
    virtual void Slot053() {}
    virtual void Slot054() {}
    virtual void Slot055() {}
    virtual void Slot056() {}
    virtual void Slot057() {}
    virtual void Slot058() {}
    virtual void Slot059() {}
    virtual void Slot060() {}
    virtual void Slot061() {}
    virtual void Slot062() {}
    virtual void Slot063() {}
    virtual void Slot064() {}
    virtual void Slot065() {}
    virtual void Slot066() {}
    virtual void Slot067() {}
    virtual void Slot068() {}
    virtual void Slot069() {}
    virtual void Slot070() {}
    virtual void Slot071() {}
    virtual void Slot072() {}
    virtual void Slot073() {}
    virtual void Slot074() {}
    virtual void Slot075() {}
    virtual void Slot076() {}
    virtual void Slot077() {}
    virtual void Slot078() {}
    virtual void Slot079() {}
    virtual void Slot080() {}
    virtual void Slot081() {}
    virtual void Slot082() {}
    virtual void Slot083() {}
    virtual void Slot084() {}
    virtual void Slot085() {}
    virtual void Slot086() {}
    virtual void Slot087() {}
    virtual void Slot088() {}
    virtual void Slot089() {}
    virtual void Slot090() {}
    virtual void Slot091() {}
    virtual void Slot092() {}
    virtual void Slot093() {}
    virtual void Slot094() {}
    virtual void Slot095() {}
    virtual void Slot096() {}
    virtual void Slot097() {}
    virtual void Slot098() {}
    virtual void Slot099() {}
    virtual void Slot100() {}
    virtual void Slot101() {}
    virtual void Slot102() {}
    virtual void Slot103() {}
    virtual void Slot104() {}
    virtual void Slot105() {}
    virtual void Slot106() {}
    virtual void Slot107() {}
    virtual void Slot108() {}
    virtual void Slot109() {}
    virtual void Slot110() {}
    virtual void Slot111() {}
    virtual void Slot112() {}
    virtual void Slot113() {}
    virtual void Slot114() {}
    virtual void Slot115() {}
    virtual void Slot116() {}
    virtual void Slot117() {}
    virtual void Slot118() {}
    virtual void Slot119() {}
    virtual void Slot120() {}
    virtual void Slot121() {}
    virtual void Slot122() {}
    virtual void Slot123() {}
    virtual void Slot124() {}
    virtual void Slot125() {}
    virtual void Slot126() {}
    virtual void Slot127() {}
    virtual void Slot128() {}
    virtual void Slot129() {}
    virtual void Slot130() {}
    virtual void Slot131() {}
    virtual void Slot132() {}
    virtual void Slot133() {}
    virtual void Slot134() {}
    virtual void Slot135() {}
    virtual void Slot136() {}
    virtual void Slot137() {}
    virtual void Slot138() {}
    virtual void Slot139() {}
    virtual void Slot140() {}
    virtual void Slot141() {}
    virtual void Slot142() {}
    virtual void Slot143() {}
    virtual void Slot144() {}
    virtual void Slot145() {}
    virtual void Slot146() {}
    virtual void Slot147() {}
    virtual void Slot148() {}
    virtual void Slot149() {}
    virtual void Slot150() {}
    virtual void Slot151() {}
    virtual void Slot152() {}
    virtual void Slot153() {}
    virtual void Slot154() {}
    virtual void Slot155() {}
    virtual void Slot156() {}
    virtual void Slot157() {}
    virtual void Slot158() {}
    virtual void Slot159() {}
    virtual void Slot160() {}
    virtual void Slot161() {}
    virtual void Slot162() {}
    virtual void Slot163() {}
    virtual void Slot164() {}
    virtual void Slot165() {}
    virtual void Slot166() {}
    virtual void Slot167() {}
    virtual void Slot168() {}
    virtual void Slot169() {}
    virtual void Slot170() {}
    virtual void Slot171() {}
    virtual void Slot172() {}
    virtual void Slot173() {}
    virtual void Slot174() {}
    virtual void Slot175() {}
    virtual void Slot176() {}
    virtual void Slot177() {}
    virtual void Slot178() {}
    virtual void Slot179() {}
    virtual void Slot180() {}
    virtual void Slot181() {}
    virtual void Slot182() {}
    virtual void Slot183() {}
    virtual void Slot184() {}
    virtual void Slot185() {}
    virtual void Slot186() {}
    virtual void Slot187() {}
    virtual void Slot188() {}
    virtual void Slot189() {}
    virtual void Slot190() {}
    virtual void Slot191() {}
    virtual void Slot192() {}
    virtual void Slot193() {}
    virtual void Slot194() {}
    virtual void Slot195() {}
    virtual void Slot196() {}
    virtual void Slot197() {}
    virtual void Slot198() {}
    virtual void Slot199() {}
    virtual void Slot200() {}
    virtual void Slot201() {}
    virtual void Slot202() {}
    virtual void Slot203() {}
    virtual void Slot204() {}
    virtual void Slot205() {}
    virtual void Slot206() {}
    virtual void Slot207() {}
    virtual void Slot208() {}
    virtual void Slot209() {}
    virtual void Slot210() {}
    virtual void Slot211() {}
    virtual void Slot212() {}
    virtual void Slot213() {}
    virtual void Slot214() {}
    virtual void Slot215() {}
    virtual void Slot216() {}
    virtual void Slot217() {}
    virtual void Slot218() {}
    virtual void Slot219() {}
    virtual void Slot220() {}
    virtual void Slot221() {}
    virtual void Slot222() {}
    virtual void Slot223() {}
    virtual bool PassesTriggerFilters(CBaseEntity_982320* pOther) { return false; }

    uint8_t m_aPrefix[0x198];
    CEntityIdentity_982320* m_pEntity;
    uint8_t m_aMid[0x7e0 - 0x1a8];
    TriggerTouchFn_982320 m_pfnTouchCallback;

    void StartTouch(CBaseEntity_982320* pOther);
};

void CTriggerCallback::StartTouch(CBaseEntity_982320* pOther) {
    if (pOther->GetPrimaryPhysicsObject() && (pOther->GetPrimaryPhysicsObject()->GetGameFlags() & 4)) {
        return;
    }
    if (!PassesTriggerFilters(pOther)) {
        return;
    }
    CScriptScope_982320* pScope = m_pEntity->m_pScope;
    if (pScope) {
        void* pTarget = pScope->m_pTarget;
        if (pTarget && m_pfnTouchCallback) {
            m_pfnTouchCallback(pTarget, pOther);
        }
    }
    BaseTrigger_StartTouch_9700d0(this, pOther);
}
