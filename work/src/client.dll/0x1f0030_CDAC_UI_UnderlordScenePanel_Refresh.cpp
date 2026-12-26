// flags: --profile valve --toolset 14.16  (chained function, whole chain verified)
// src: RTTI CDAC_UI_UnderlordScenePanel (client.dll 0x1f0030)
// guess: member and method names are placeholders; CUtlString from the shared header with ~CUtlString purging out of line
class CUtlString {
public:
  explicit CUtlString(const char *pValue) : m_pString(0) { Set(pValue); }
  ~CUtlString() { if (m_pString) Purge(); }
  const char *Get() const { return m_pString ? m_pString : ""; }
  void Set(const char *pValue);
  void Purge();
  char *m_pString;
};
struct CDAC_UI_UnderlordScenePanel {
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
  virtual void OnLoaded();
  bool Refresh();
  void SetSceneName(const char *psz);
  char unk8[0x60 - 8];
  bool m_bEnabled;
  char unk61[7];
  CUtlString m_Scene;
};
static_assert(__builtin_offsetof(CDAC_UI_UnderlordScenePanel, m_bEnabled) == 0x60, "layout");
static_assert(__builtin_offsetof(CDAC_UI_UnderlordScenePanel, m_Scene) == 0x68, "layout");
bool CDAC_UI_UnderlordScenePanel::Refresh() {
  if (m_bEnabled) {
    CUtlString name(m_Scene.Get());
    SetSceneName(name.Get());
  }
  OnLoaded();
  return true;
}
