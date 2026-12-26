// flags: --profile valve --toolset 14.16  (chained function, whole chain verified)
// guess: layout of the global-vars object (curtime +0x10, lazy-update callback +0x28, flags +0x30/+0x31); names are placeholders
struct CGlobalVarsLazy {
  char unk0[0x10];
  float curtime;
  char unk14[0x8];
  float frametime;
  char unk20[0x8];
  void (*pfnUpdate)(int);
  bool bFlagA;
  bool bFlagB;
  float GetCurTime() {
    if (!bFlagB && !bFlagA && pfnUpdate) pfnUpdate(1);
    return curtime;
  }
};
static_assert(__builtin_offsetof(CGlobalVarsLazy, curtime) == 0x10, "layout");
static_assert(__builtin_offsetof(CGlobalVarsLazy, frametime) == 0x1c, "layout");
static_assert(__builtin_offsetof(CGlobalVarsLazy, pfnUpdate) == 0x28, "layout");
static_assert(__builtin_offsetof(CGlobalVarsLazy, bFlagA) == 0x30, "layout");
static_assert(__builtin_offsetof(CGlobalVarsLazy, bFlagB) == 0x31, "layout");
extern CGlobalVarsLazy *gpGlobals;
inline float CurTime() { return !gpGlobals ? 0.0f : gpGlobals->GetCurTime(); }

// src: RTTI CDACCS_Combat (client.dll 0x67c2c0)

struct CBaseEntX {
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot60();
  virtual void Slot61();
  virtual void Slot62();
  virtual void Slot63();
  virtual void Slot64();
  virtual void Slot65();
  virtual void Slot66();
  virtual void Slot67();
  virtual void Slot68();
  virtual void Slot69();
  virtual void Slot70();
  virtual void Slot71();
  virtual void Slot72();
  virtual void Slot73();
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual void Slot107();
  virtual void Slot108();
  virtual void Slot109();
  virtual void Slot110();
  virtual void Slot111();
  virtual void Slot112();
  virtual void Slot113();
  virtual void Slot114();
  virtual void Slot115();
  virtual void Slot116();
  virtual void Slot117();
  virtual void Slot118();
  virtual void Slot119();
  virtual void Slot120();
  virtual void Slot121();
  virtual void Slot122();
  virtual void Slot123();
  virtual void Slot124();
  virtual void Slot125();
  virtual void Refresh();
};
struct CombatEvent_t { char unk0[8]; CBaseEntX *pEntity; char unk10[0x24 - 0x10]; float flDamage; };
static_assert(__builtin_offsetof(CombatEvent_t, pEntity) == 0x8, "layout");
static_assert(__builtin_offsetof(CombatEvent_t, flDamage) == 0x24, "layout");
class CDACCS_Combat {
public:
  void OnDamage(CombatEvent_t *pEvent);
};
struct CBaseEntX2 : CBaseEntX { char unk8[0x968 - 8]; float m_flHealth; char unk96c[0x9f8 - 0x96c]; int m_nState; };
static_assert(__builtin_offsetof(CBaseEntX2, m_flHealth) == 0x968, "layout");
static_assert(__builtin_offsetof(CBaseEntX2, m_nState) == 0x9f8, "layout");
void UpdateHealth(CBaseEntX2 *p, float amount);
void CDACCS_Combat::OnDamage(CombatEvent_t *pEvent) {
  CBaseEntX2 *pEnt = (CBaseEntX2 *)pEvent->pEntity;
  if (!pEnt) return;
  float flDamage = pEvent->flDamage;
  if (flDamage > gpGlobals->frametime * 2.0f) {
    pEnt->Refresh();
    if (pEnt->m_nState == 5) {
      pEnt->m_flHealth -= flDamage;
      UpdateHealth(pEnt, flDamage);
      pEnt->Refresh();
    }
  }
}
