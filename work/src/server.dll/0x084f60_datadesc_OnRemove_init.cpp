// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// single-field datadesc init (type 0x16 name + shared default ptr); CFieldDesc is 16-aligned (explains movdqa for p4/p5 and unmerged p1/p2).
// src: FUN_084f60
struct __declspec(align(16)) CFieldDesc {
    CFieldDesc(int t, const char* pName, void* p0, int nSize) {
        m_nType = t; m_flTol = 0.0f; m_pName = pName; m_p0 = p0; m_p1 = 0; m_p2 = 0; m_p3 = 0; m_nFlags = 0; m_nSize = nSize; m_p4 = 0; m_p5 = 0;
    }
    int m_nType; const char* m_pName; void* m_p0; void* m_p1; void* m_p2; int m_nSize; float m_flTol; void* m_p3; short m_nFlags; void* m_p4; void* m_p5;
};
struct CDescBlock {
    CDescBlock(int t, const char* p, void* p0, int n) : m_Desc(t, p, p0, n) {}
    char m_Header[0x18]; CFieldDesc m_Desc;
};
struct CDataMap { void* m_pDataDesc; int m_nNumFields; void* m_pPad; void* m_pBaseMap; };
extern CDataMap g_DataMap; extern CDataMap g_BaseMap; extern void* g_pDefault;
void FUN_084f60() {
    g_DataMap.m_pBaseMap = &g_BaseMap;
    static CDescBlock s_Block(0x16, "OnRemove", g_pDefault, 0x28);
    g_DataMap.m_nNumFields = 1;
    g_DataMap.m_pDataDesc = &s_Block;
}
