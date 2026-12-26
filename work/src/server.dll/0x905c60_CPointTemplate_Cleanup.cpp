// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CPointTemplate (server.dll 0x905c60)
struct IEntityListLike {
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual void V9();
  virtual void V10();
  virtual void V11();
  virtual void V12();
  virtual void V13();
  virtual void V14();
  virtual void V15();
  virtual void V16();
  virtual void V17();
  virtual void V18();
  virtual void V19();
  virtual void V20();
  virtual void V21();
  virtual void V22();
  virtual void V23();
  virtual void V24();
  virtual void V25();
  virtual void V26();
  virtual void V27();
  virtual void V28();
  virtual void V29();
  virtual void V30();
  virtual void V31();
  virtual void V32();
  virtual void V33();
  virtual void V34();
  virtual void V35();
  virtual void V36();
  virtual void V37();
  virtual void V38();
  virtual void V39();
  virtual void V40();
  virtual void V41();
  virtual void V42();
  virtual void V43();
  virtual void V44();
  virtual void V45();
  virtual void V46();
  virtual void V47();
  virtual void V48();
  virtual void V49();
  virtual void V50();
  virtual void V51();
  virtual void V52();
  virtual void V53();
  virtual void V54();
  virtual void V55();
  virtual void* Release(int nId, void* p);
};
extern IEntityListLike* g_pEntityList;
struct CBasePointEnt { void OnBase(); };
struct CPointTemplate : CBasePointEnt {
  char unk0[0x490 - 1];
  int m_nSpawned;
  int unk494;
  int* m_pSpawnedIds;
  int unk4a0[2];
  int m_nField;
  void Cleanup();
};
static_assert(__builtin_offsetof(CPointTemplate, m_nSpawned) == 0x490, "layout");
static_assert(__builtin_offsetof(CPointTemplate, m_pSpawnedIds) == 0x498, "layout");
static_assert(__builtin_offsetof(CPointTemplate, m_nField) == 0x4a8, "layout");
void CPointTemplate::Cleanup() {
  OnBase();
  long long n = m_nSpawned;
  if (n > 0) {
    long long i = 0;
    do {
      g_pEntityList->Release(m_pSpawnedIds[i], 0);
      i++;
    } while (i < n);
  }
  m_nSpawned = 0;
  m_nField = 0;
}
