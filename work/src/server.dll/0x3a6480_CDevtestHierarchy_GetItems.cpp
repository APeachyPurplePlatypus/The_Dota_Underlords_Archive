// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CDevtestHierarchy (server.dll 0x3a6480)
struct IItemList {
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
  virtual int Count();
  virtual void V13();
  virtual void* Get(int i);
};
struct CItemOwner { char unk0[0x250]; IItemList* m_pList; };
static_assert(__builtin_offsetof(CItemOwner, m_pList) == 0x250, "layout");
struct IOwnerSource {
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual CItemOwner* GetOwner();
};
struct CSourceHolder { char unk0[8]; IOwnerSource* m_pSource; };
static_assert(__builtin_offsetof(CSourceHolder, m_pSource) == 0x8, "layout");
struct CDevtestHierarchy {
  char unk0[0x38];
  CSourceHolder* m_pHolder;
  int GetItems(void** pOut, int nMax);
};
static_assert(__builtin_offsetof(CDevtestHierarchy, m_pHolder) == 0x38, "layout");
int CDevtestHierarchy::GetItems(void** pOut, int nMax) {
  if (m_pHolder) {
    CItemOwner* pOwner = m_pHolder->m_pSource->GetOwner();
    if (pOwner) {
      IItemList* pList = pOwner->m_pList;
      if (pList) {
        int n = pList->Count();
        if (n < nMax)
          nMax = n;
        for (int i = 0; i < nMax; i++)
          pOut[i] = pList->Get(i);
        return nMax;
      }
    }
  }
  return 0;
}
