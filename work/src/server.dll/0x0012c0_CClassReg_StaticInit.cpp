// src: FUN_0012c0 (server.dll 0x0012c0); class-registration function-local static, ctor default name str "CBaseClientUIEntity"
// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-   (also matches with /d2MarkStaticBodiesCold- added)
struct CClassReg { const char* m_pName; const char* m_pDisplayName; CClassReg* m_pNext;
  CClassReg(const char* p = "CBaseClientUIEntity") : m_pNext(0) { m_pName = p; m_pDisplayName = p; } };
CClassReg* g_pClassRegHead;
void FUN_0012c0() {
  static CClassReg s_reg[1];
  s_reg[0].m_pNext = g_pClassRegHead;
  g_pClassRegHead = &s_reg[0];
}
