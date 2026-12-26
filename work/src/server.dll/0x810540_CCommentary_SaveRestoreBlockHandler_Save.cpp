// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CCommentary_SaveRestoreBlockHandler (server.dll 0x810540)
struct IGlobalObj {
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
  virtual void* GetState();
};
struct ISave {
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void WriteObject(IGlobalObj* pObj, void* pState);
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
  virtual void WriteBools(const bool* pData, int nCount);
};
extern bool g_bCommentaryActive;
extern IGlobalObj* g_pCommentaryObj;
struct CCommentary_SaveRestoreBlockHandler {
  void Save(ISave* pSave);
};
void CCommentary_SaveRestoreBlockHandler::Save(ISave* pSave) {
  pSave->WriteBools(&g_bCommentaryActive, 1);
  if (g_bCommentaryActive)
    pSave->WriteObject(g_pCommentaryObj, g_pCommentaryObj->GetState());
}
