// flags: --profile valve --toolset 14.16 (late-save CHAININFO chain, whole chain verified; also matches 14.0, 14.29.30037 +/-Ob3)
// src: RTTI CEntitySystem (server.dll 0xb2a8e0, client.dll 0xa58510)
struct IListener {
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
  virtual void Notify(int a, int b);
};
struct CListenerRef { IListener* p; };
struct CItem { CListenerRef* m_pRef; int a; int b; };
extern bool g_bNotifying;
struct CEntitySystem {
  void NotifyAll(int n, CItem* pItems);
};
void CEntitySystem::NotifyAll(int n, CItem* pItems) {
  for (long long i = 0; i < n; i++) {
    IListener* l = !pItems[i].m_pRef ? 0 : pItems[i].m_pRef->p;
    g_bNotifying = false;
    l->Notify(pItems[i].a, pItems[i].b);
  }
}
