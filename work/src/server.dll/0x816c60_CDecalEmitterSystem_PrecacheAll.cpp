// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CDecalEmitterSystem (server.dll 0x816c60)
struct ISoundSystemLike {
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
  virtual int Resolve(const char* pszName, int nFlags);
};
extern ISoundSystemLike* g_pSoundSystem;
struct DecalEntry { unsigned short m_nKey; unsigned short unk2; int m_nIndex; int unk8; };
static_assert(__builtin_offsetof(DecalEntry, m_nIndex) == 0x4, "layout");
struct CDecalNameTable { const char* Lookup(const unsigned short* pKey); };
struct CDecalEmitterSystem {
  char unk0[0x20];
  int m_nEntries;
  int unk24;
  DecalEntry* m_pEntries;
  char unk30[0x68 - 0x30];
  CDecalNameTable m_Names;
  void PrecacheAll();
};
static_assert(__builtin_offsetof(CDecalEmitterSystem, m_nEntries) == 0x20, "layout");
static_assert(__builtin_offsetof(CDecalEmitterSystem, m_pEntries) == 0x28, "layout");
static_assert(__builtin_offsetof(CDecalEmitterSystem, m_Names) == 0x68, "layout");
void CDecalEmitterSystem::PrecacheAll() {
  long long n = m_nEntries;
  if (n > 0) {
    unsigned long long off = 0;
    do {
      char* pBase = (char*)m_pEntries;
      unsigned short key = *(unsigned short*)(pBase + off);
      int idx = g_pSoundSystem->Resolve(m_Names.Lookup(&key), 0);
      *(int*)(pBase + off + 4) = idx;
      off += 12;
    } while (--n);
  }
}
