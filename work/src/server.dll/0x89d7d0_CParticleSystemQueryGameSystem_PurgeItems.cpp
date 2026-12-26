// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CParticleSystemQueryGameSystem (server.dll 0x89d7d0)
void SizedFree(void* p, int nSize);
struct CParticleSystemQueryGameSystem {
  char unk0[0x88];
  int m_nCount;
  int unk8c;
  void** m_pItems;
  void PurgeItems();
};
static_assert(__builtin_offsetof(CParticleSystemQueryGameSystem, m_nCount) == 0x88, "layout");
static_assert(__builtin_offsetof(CParticleSystemQueryGameSystem, m_pItems) == 0x90, "layout");
void CParticleSystemQueryGameSystem::PurgeItems() {
  long long n = m_nCount;
  if (n > 0) {
    long long i = 0;
    do {
      SizedFree(m_pItems[i], 0x10);
      i++;
    } while (i < n);
  }
  m_nCount = 0;
}
