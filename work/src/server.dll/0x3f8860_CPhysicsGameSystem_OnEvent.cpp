// flags: --profile valve --toolset 14.16  (chain)
// src: RTTI CPhysicsGameSystem (server.dll 0x3f8860)
struct IPhysObject2 { virtual ~IPhysObject2(); virtual void Shutdown(); };
extern bool g_bPhysInit;
extern IPhysObject2* g_pPhysObjects[2];
struct CPhysicsGameSystem {
  void Apply(unsigned char a, unsigned char b);
  void OnEvent(const unsigned char* pArgs);
};
void CPhysicsGameSystem::OnEvent(const unsigned char* pArgs) {
  if (g_bPhysInit) {
    g_bPhysInit = false;
    for (int i = 0; i < 2; i++) {
      if (g_pPhysObjects[i]) {
        g_pPhysObjects[i]->Shutdown();
        delete g_pPhysObjects[i];
        g_pPhysObjects[i] = 0;
      }
    }
  }
  Apply(pArgs[0], pArgs[1]);
}
