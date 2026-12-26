// src: RTTI (.?AVC_BaseCombatCharacter@@);
//      disasm client.dll:0x7a6280 (173 B), helper client.dll:0x259a60 (CGameSceneNode::CalcAbsPosition).
// src: guess - IsEntityWithinRange (tests two entity reference positions and scene node abs origin).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

struct Vector3_t {
    float x;
    float y;
    float z;
};

struct CGameSceneNodeSimple {
    uint8_t m_aHead[0x108]; // RULE-EXCEPTION: filler-member, opaque fields before m_vecAbsOrigin (+0x108)
    Vector3_t m_vecAbsOrigin; // +0x108

    void CalcAbsPosition(); // src: client.dll:0x259a60
};
static_assert(offsetof(CGameSceneNodeSimple, m_vecAbsOrigin) == 0x108, "m_vecAbsOrigin offset");

class CEntityPositionTarget {
public:
    virtual ~CEntityPositionTarget() = default;
    virtual const Vector3_t& GetWorldSpaceCenter(Vector3_t& out) = 0; // placeholder offset
    uint8_t m_aPad[0x280]; // RULE-EXCEPTION: filler-member, opaque entity fields before m_pGameSceneNode (+0x288)
    CGameSceneNodeSimple* m_pGameSceneNode; // +0x288
};
static_assert(offsetof(CEntityPositionTarget, m_pGameSceneNode) == 0x288, "m_pGameSceneNode offset");

class C_BaseCombatCharacterTarget {
public:
    virtual void Slot0() = 0;   virtual void Slot1() = 0;   virtual void Slot2() = 0;   virtual void Slot3() = 0;
    virtual void Slot4() = 0;   virtual void Slot5() = 0;   virtual void Slot6() = 0;   virtual void Slot7() = 0;
    virtual void Slot8() = 0;   virtual void Slot9() = 0;   virtual void Slot10() = 0;  virtual void Slot11() = 0;
    virtual void Slot12() = 0;  virtual void Slot13() = 0;  virtual void Slot14() = 0;  virtual void Slot15() = 0;
    virtual void Slot16() = 0;  virtual void Slot17() = 0;  virtual void Slot18() = 0;  virtual void Slot19() = 0;
    virtual void Slot20() = 0;  virtual void Slot21() = 0;  virtual void Slot22() = 0;  virtual void Slot23() = 0;
    virtual void Slot24() = 0;  virtual void Slot25() = 0;  virtual void Slot26() = 0;  virtual void Slot27() = 0;
    virtual void Slot28() = 0;  virtual void Slot29() = 0;  virtual void Slot30() = 0;  virtual void Slot31() = 0;
    virtual void Slot32() = 0;  virtual void Slot33() = 0;  virtual void Slot34() = 0;  virtual void Slot35() = 0;
    virtual void Slot36() = 0;  virtual void Slot37() = 0;  virtual void Slot38() = 0;  virtual void Slot39() = 0;
    virtual void Slot40() = 0;  virtual void Slot41() = 0;  virtual void Slot42() = 0;  virtual void Slot43() = 0;
    virtual void Slot44() = 0;  virtual void Slot45() = 0;  virtual void Slot46() = 0;  virtual void Slot47() = 0;
    virtual void Slot48() = 0;  virtual void Slot49() = 0;  virtual void Slot50() = 0;  virtual void Slot51() = 0;
    virtual void Slot52() = 0;  virtual void Slot53() = 0;  virtual void Slot54() = 0;  virtual void Slot55() = 0;
    virtual void Slot56() = 0;  virtual void Slot57() = 0;  virtual void Slot58() = 0;
    virtual Vector3_t GetFirstPos() = 0;   // +0x1d8 (slot 59)
    virtual void Slot60() = 0;  virtual void Slot61() = 0;  virtual void Slot62() = 0;  virtual void Slot63() = 0;
    virtual void Slot64() = 0;  virtual void Slot65() = 0;  virtual void Slot66() = 0;  virtual void Slot67() = 0;
    virtual void Slot68() = 0;  virtual void Slot69() = 0;  virtual void Slot70() = 0;  virtual void Slot71() = 0;
    virtual void Slot72() = 0;  virtual void Slot73() = 0;  virtual void Slot74() = 0;  virtual void Slot75() = 0;
    virtual void Slot76() = 0;  virtual void Slot77() = 0;  virtual void Slot78() = 0;  virtual void Slot79() = 0;
    virtual void Slot80() = 0;  virtual void Slot81() = 0;  virtual void Slot82() = 0;  virtual void Slot83() = 0;
    virtual void Slot84() = 0;  virtual void Slot85() = 0;  virtual void Slot86() = 0;  virtual void Slot87() = 0;
    virtual void Slot88() = 0;  virtual void Slot89() = 0;  virtual void Slot90() = 0;  virtual void Slot91() = 0;
    virtual void Slot92() = 0;  virtual void Slot93() = 0;  virtual void Slot94() = 0;  virtual void Slot95() = 0;
    virtual void Slot96() = 0;  virtual void Slot97() = 0;  virtual void Slot98() = 0;  virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0; virtual void Slot107() = 0;
    virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0; virtual void Slot115() = 0;
    virtual void Slot116() = 0; virtual void Slot117() = 0; virtual void Slot118() = 0; virtual void Slot119() = 0;
    virtual void Slot120() = 0; virtual void Slot121() = 0; virtual void Slot122() = 0; virtual void Slot123() = 0;
    virtual void Slot124() = 0; virtual void Slot125() = 0; virtual void Slot126() = 0; virtual void Slot127() = 0;
    virtual void Slot128() = 0; virtual void Slot129() = 0; virtual void Slot130() = 0; virtual void Slot131() = 0;
    virtual void Slot132() = 0; virtual void Slot133() = 0; virtual void Slot134() = 0; virtual void Slot135() = 0;
    virtual void Slot136() = 0; virtual void Slot137() = 0; virtual void Slot138() = 0; virtual void Slot139() = 0;
    virtual void Slot140() = 0; virtual void Slot141() = 0; virtual void Slot142() = 0; virtual void Slot143() = 0;
    virtual void Slot144() = 0; virtual void Slot145() = 0; virtual void Slot146() = 0; virtual void Slot147() = 0;
    virtual void Slot148() = 0; virtual void Slot149() = 0; virtual void Slot150() = 0; virtual void Slot151() = 0;
    virtual void Slot152() = 0; virtual void Slot153() = 0; virtual void Slot154() = 0; virtual void Slot155() = 0;
    virtual void Slot156() = 0; virtual void Slot157() = 0; virtual void Slot158() = 0; virtual void Slot159() = 0;
    virtual void Slot160() = 0; virtual void Slot161() = 0; virtual void Slot162() = 0; virtual void Slot163() = 0;
    virtual void Slot164() = 0; virtual void Slot165() = 0; virtual void Slot166() = 0; virtual void Slot167() = 0;
    virtual void Slot168() = 0;
    virtual void GetSecondPos(Vector3_t* pOut) = 0;  // +0x548 (slot 169)
    uint8_t m_aHead[0x280]; // RULE-EXCEPTION: filler-member, opaque entity fields before m_pGameSceneNode (+0x288)
    CGameSceneNodeSimple* m_pGameSceneNode; // +0x288
};
static_assert(offsetof(C_BaseCombatCharacterTarget, m_pGameSceneNode) == 0x288, "m_pGameSceneNode offset");

class C_BaseCombatCharacter {
public:
    virtual void Slot0();   virtual void Slot1();   virtual void Slot2();   virtual void Slot3();
    virtual void Slot4();   virtual void Slot5();   virtual void Slot6();   virtual void Slot7();
    virtual void Slot8();   virtual void Slot9();   virtual void Slot10();  virtual void Slot11();
    virtual void Slot12();  virtual void Slot13();  virtual void Slot14();  virtual void Slot15();
    virtual void Slot16();  virtual void Slot17();  virtual void Slot18();  virtual void Slot19();
    virtual void Slot20();  virtual void Slot21();  virtual void Slot22();  virtual void Slot23();
    virtual void Slot24();  virtual void Slot25();  virtual void Slot26();  virtual void Slot27();
    virtual void Slot28();  virtual void Slot29();  virtual void Slot30();  virtual void Slot31();
    virtual void Slot32();  virtual void Slot33();  virtual void Slot34();  virtual void Slot35();
    virtual void Slot36();  virtual void Slot37();  virtual void Slot38();  virtual void Slot39();
    virtual void Slot40();  virtual void Slot41();  virtual void Slot42();  virtual void Slot43();
    virtual void Slot44();  virtual void Slot45();  virtual void Slot46();  virtual void Slot47();
    virtual void Slot48();  virtual void Slot49();  virtual void Slot50();  virtual void Slot51();
    virtual void Slot52();  virtual void Slot53();  virtual void Slot54();  virtual void Slot55();
    virtual void Slot56();  virtual void Slot57();  virtual void Slot58();  virtual void Slot59();
    virtual void Slot60();  virtual void Slot61();  virtual void Slot62();  virtual void Slot63();
    virtual void Slot64();  virtual void Slot65();  virtual void Slot66();  virtual void Slot67();
    virtual void Slot68();  virtual void Slot69();  virtual void Slot70();  virtual void Slot71();
    virtual void Slot72();  virtual void Slot73();  virtual void Slot74();  virtual void Slot75();
    virtual void Slot76();  virtual void Slot77();  virtual void Slot78();  virtual void Slot79();
    virtual void Slot80();  virtual void Slot81();  virtual void Slot82();  virtual void Slot83();
    virtual void Slot84();  virtual void Slot85();  virtual void Slot86();  virtual void Slot87();
    virtual void Slot88();  virtual void Slot89();  virtual void Slot90();  virtual void Slot91();
    virtual void Slot92();  virtual void Slot93();  virtual void Slot94();  virtual void Slot95();
    virtual void Slot96();  virtual void Slot97();  virtual void Slot98();  virtual void Slot99();
    virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103();
    virtual void Slot104(); virtual void Slot105(); virtual void Slot106(); virtual void Slot107();
    virtual void Slot108(); virtual void Slot109(); virtual void Slot110(); virtual void Slot111();
    virtual void Slot112(); virtual void Slot113(); virtual void Slot114(); virtual void Slot115();
    virtual void Slot116(); virtual void Slot117(); virtual void Slot118(); virtual void Slot119();
    virtual void Slot120(); virtual void Slot121(); virtual void Slot122(); virtual void Slot123();
    virtual void Slot124(); virtual void Slot125(); virtual void Slot126(); virtual void Slot127();
    virtual void Slot128(); virtual void Slot129(); virtual void Slot130(); virtual void Slot131();
    virtual void Slot132(); virtual void Slot133(); virtual void Slot134(); virtual void Slot135();
    virtual void Slot136(); virtual void Slot137(); virtual void Slot138(); virtual void Slot139();
    virtual void Slot140(); virtual void Slot141(); virtual void Slot142(); virtual void Slot143();
    virtual void Slot144(); virtual void Slot145(); virtual void Slot146(); virtual void Slot147();
    virtual void Slot148(); virtual void Slot149(); virtual void Slot150(); virtual void Slot151();
    virtual void Slot152(); virtual void Slot153(); virtual void Slot154(); virtual void Slot155();
    virtual void Slot156(); virtual void Slot157(); virtual void Slot158(); virtual void Slot159();
    virtual void Slot160(); virtual void Slot161(); virtual void Slot162(); virtual void Slot163();
    virtual void Slot164(); virtual void Slot165(); virtual void Slot166(); virtual void Slot167();
    virtual void Slot168(); virtual void Slot169(); virtual void Slot170(); virtual void Slot171();
    virtual void Slot172(); virtual void Slot173(); virtual void Slot174(); virtual void Slot175();
    virtual void Slot176(); virtual void Slot177(); virtual void Slot178(); virtual void Slot179();
    virtual void Slot180(); virtual void Slot181(); virtual void Slot182(); virtual void Slot183();
    virtual void Slot184(); virtual void Slot185(); virtual void Slot186(); virtual void Slot187();
    virtual void Slot188(); virtual void Slot189(); virtual void Slot190(); virtual void Slot191();
    virtual void Slot192(); virtual void Slot193(); virtual void Slot194(); virtual void Slot195();
    virtual void Slot196(); virtual void Slot197(); virtual void Slot198(); virtual void Slot199();
    virtual void Slot200(); virtual void Slot201(); virtual void Slot202(); virtual void Slot203();
    virtual void Slot204(); virtual void Slot205(); virtual void Slot206(); virtual void Slot207();
    virtual void Slot208(); virtual void Slot209(); virtual void Slot210(); virtual void Slot211();
    virtual void Slot212(); virtual void Slot213(); virtual void Slot214(); virtual void Slot215();
    virtual void Slot216(); virtual void Slot217(); virtual void Slot218(); virtual void Slot219();
    virtual void Slot220(); virtual void Slot221(); virtual void Slot222(); virtual void Slot223();
    virtual void Slot224(); virtual void Slot225(); virtual void Slot226(); virtual void Slot227();
    virtual void Slot228(); virtual void Slot229(); virtual void Slot230(); virtual void Slot231();
    virtual void Slot232(); virtual void Slot233(); virtual void Slot234(); virtual void Slot235();
    virtual void Slot236(); virtual void Slot237(); virtual void Slot238(); virtual void Slot239();
    virtual void Slot240(); virtual void Slot241(); virtual void Slot242(); virtual void Slot243();
    virtual void Slot244(); virtual void Slot245(); virtual void Slot246(); virtual void Slot247();
    virtual void Slot248(); virtual void Slot249(); virtual void Slot250(); virtual void Slot251();
    virtual void Slot252(); virtual void Slot253(); virtual void Slot254(); virtual void Slot255();
    virtual void Slot256(); virtual void Slot257(); virtual void Slot258(); virtual void Slot259();
    virtual void Slot260(); virtual void Slot261(); virtual void Slot262(); virtual void Slot263();
    virtual void Slot264(); virtual void Slot265(); virtual void Slot266(); virtual void Slot267();
    virtual void Slot268();
    virtual bool IsPosWithinRange(const Vector3_t& pos, float flRange); // +0x868 (slot 269)
    virtual bool IsEntityWithinRange(C_BaseCombatCharacterTarget* pOther, float flRange); // src: guess - client.dll:0x7a6280
};

// client.dll:0x7a6280 (173 B)
bool C_BaseCombatCharacter::IsEntityWithinRange(C_BaseCombatCharacterTarget* pOther, float flRange) {
    return IsPosWithinRange(pOther->GetFirstPos(), flRange) ||
           IsPosWithinRange([&]() { Vector3_t v; pOther->GetSecondPos(&v); return v; }(), flRange) ||
           [&]() { CGameSceneNodeSimple* n = pOther->m_pGameSceneNode; n->CalcAbsPosition(); return IsPosWithinRange(n->m_vecAbsOrigin, flRange); }();
}
