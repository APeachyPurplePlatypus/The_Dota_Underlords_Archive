// flags: --profile valve --toolset 14.16 (late-save CHAININFO chain, whole chain verified; also matches 14.0, 14.29.30037 +/-Ob3)
// src: RTTI CGlobalState (server.dll 0x864b90)
struct CSub { const unsigned short* Get(unsigned short* pKey); };
struct CEntry { unsigned short a; unsigned short b; int c; int d; };
struct CGlobalState {
  char unk0[0x10];
  CSub m_Sub;
  char unk10[0x7c];
  int m_nCount;
  char unk90[4];
  CEntry* m_pEntries;
  void Update(int i);
};
static_assert(__builtin_offsetof(CGlobalState, m_Sub) == 0x10, "layout");
static_assert(__builtin_offsetof(CGlobalState, m_nCount) == 0x8c, "layout");
static_assert(__builtin_offsetof(CGlobalState, m_pEntries) == 0x98, "layout");
void CGlobalState::Update(int i) {
  unsigned short key;
  if (i >= 0 && i < m_nCount) {
    CEntry& e = m_pEntries[i];
    e.b = *m_Sub.Get(&key);
  }
}
