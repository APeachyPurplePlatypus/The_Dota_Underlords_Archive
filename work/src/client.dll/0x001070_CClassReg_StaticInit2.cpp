// src: FUN_001070 (client.dll 0x001070); class-registration function-local static, strings "C_BaseClientUIEntity" / "CBaseClientUIEntity"
// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
struct CClassReg { const char* m_pName; const char* m_pDisplayName; CClassReg* m_pNext;
  CClassReg(const char* p, const char* q) : m_pNext(0) { m_pName = p; m_pDisplayName = q; } };
CClassReg* g_pClassRegHead;
void FUN_001070() {
  static CClassReg s_reg("C_BaseClientUIEntity", "CBaseClientUIEntity");
  s_reg.m_pNext = g_pClassRegHead;
  g_pClassRegHead = &s_reg;
}
