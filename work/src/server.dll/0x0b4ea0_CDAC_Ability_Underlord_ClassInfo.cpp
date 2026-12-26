// src: str "CDAC_Ability_Underlord" / "dac_ability" (FUN_0b4ea0), nested entity class-info function-local statics
// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
struct CClassInfo;
extern char g_A1[], g_A2[], g_B1[], g_B2[];
extern CClassInfo* GetRootInfo();
CClassInfo* GetBaseModelInfo();
template <CClassInfo* (*pfnParent)()> struct TClassInfo;
struct CClassInfo {
    const char* m_pMapName; const char* m_pClassName; const char* m_pClassName2; void* m_pReserved;
    CClassInfo* m_pParent; void* m_pA; void* m_pB;
};
template <CClassInfo* (*pfnParent)()>
struct TClassInfo : CClassInfo {
    TClassInfo(const char* pMap, const char* pClass, void* pA, void* pB) {
        m_pMapName = pMap; m_pClassName = pClass; m_pClassName2 = pClass; m_pReserved = 0;
        m_pParent = pfnParent();
        m_pA = pA; m_pB = pB;
    }
};
CClassInfo* GetBaseModelInfo() {
    static TClassInfo<GetRootInfo> s_b("dac_ability", "CDAC_Ability", g_B1, g_B2);
    return &s_b;
}
CClassInfo* FUN_0b4ea0() {
    static TClassInfo<GetBaseModelInfo> s_a("dac_ability_underlord", "CDAC_Ability_Underlord", g_A1, g_A2);
    return &s_a;
}
