// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CHLTVDirector (server.dll 0x86e2c0)
struct IMessageSystem {
  virtual void V0(); virtual void V1();
  virtual void* Register(int nId, const char* pszName, int nSize, void* pCtx, bool bA, bool bB);
  virtual void Send(void* pTarget, void* pMsgType, void* pEntity);
};
extern IMessageSystem* g_pMessageSystem;
extern void* g_pHLTVMsgType;
extern const char g_szHLTVMsgName[];
struct CHLTVDirector {
  char unk0[0x398];
  void* m_pEntity;
  void Notify(void* pUnused, void* pTarget);
};
static_assert(__builtin_offsetof(CHLTVDirector, m_pEntity) == 0x398, "layout");
void CHLTVDirector::Notify(void* pUnused, void* pTarget) {
  void* pEntity = m_pEntity;
  if (pEntity) {
    IMessageSystem* pSys = g_pMessageSystem;
    if (!g_pHLTVMsgType)
      g_pHLTVMsgType = pSys->Register(0xcf, g_szHLTVMsgName, 0x40, 0, true, false);
    pSys->Send(pTarget, g_pHLTVMsgType, pEntity);
  }
}
