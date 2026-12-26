// flags: --profile valve --toolset 14.16 (late-save CHAININFO chain, whole chain verified; also matches 14.0, 14.29.30037 +/-Ob3)
// src: RTTI CSaveRestoreBlockSet (server.dll 0x7356b0, client.dll 0x6f6460)
struct ISaveRestoreBlockHandler {
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Callback();
};
struct CSaveRestoreBlockSet {
  virtual void v0();
  void* m_pf8; void* m_pf10;
  int m_nCount;
  int m_nGrow;
  ISaveRestoreBlockHandler** m_ppBlocks;
  void CallAll();
};
void CSaveRestoreBlockSet::CallAll() {
  for (int i = 0; i < m_nCount; i++)
    m_ppBlocks[i]->Callback();
}
