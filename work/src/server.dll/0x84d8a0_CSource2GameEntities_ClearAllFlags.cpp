// flags: --profile valve --toolset 14.16 (late-save CHAININFO chain, whole chain verified; also matches 14.0, 14.29.30037 +/-Ob3)
// src: RTTI CSource2GameEntities (server.dll 0x84d8a0)
struct CEntityInstance {
  char unk0[0x17a];
  short m_sFlags;
};
static_assert(__builtin_offsetof(CEntityInstance, m_sFlags) == 0x17a, "layout");
struct CEntityIterator {
  CEntityIterator(int nStart, int nFlags);
  CEntityInstance* First();
  CEntityInstance* Next();
  void* m_pa; void* m_pb; void* m_pc; void* m_pd;
};
struct CSource2GameEntities {
  static void ClearAllFlags();
};
void CSource2GameEntities::ClearAllFlags() {
  CEntityIterator it(0, 0);
  for (CEntityInstance* p = it.First(); p; p = it.Next())
    p->m_sFlags = 0;
}
