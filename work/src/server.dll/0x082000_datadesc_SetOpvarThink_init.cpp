// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: FUN_082000
struct __declspec(align(16)) CFieldDesc {
    CFieldDesc(int t, void* p1) {
        m_nType = t; m_flTol = 0.0f; m_pName = 0; m_p0 = 0; m_p1 = p1; m_p2 = 0; m_nSize = 0; m_p3 = 0; m_nFlags = 0; m_p4 = 0; m_p5 = 0;
    }
    int m_nType; const char* m_pName; void* m_p0; void* m_p1; void* m_p2; int m_nSize; float m_flTol; void* m_p3; short m_nFlags; void* m_p4; void* m_p5;
};
struct CRecHead { CRecHead(const char* n, int o, short c) { m_pMember = n; m_nOffset = o; m_nCount = c; } char m_cFlags; const char* m_pMember; int m_nOffset; short m_nCount; };
struct CRec { CRec(const char* m, int o, short c, int t, void* p1) : m_Head(m, o, c), m_Desc(t, p1) {} CRecHead m_Head; CFieldDesc m_Desc; };
struct CDataMap { void* m_pDataDesc; int m_nNumFields; void* m_pPad; void* m_pBaseMap; };
extern CDataMap g_DataMap; extern CDataMap g_BaseMap; 
const char* HashInput(const char* pClass, const char* pFunc);
void ThinkFn();
void FUN_082000() {
    g_DataMap.m_pBaseMap = &g_BaseMap;
    static CRec s_Rec(HashInput("CSoundOpvarSetOBBEntity", "SetOpvarThink"), 0, 1, 0x20, ThinkFn);
    g_DataMap.m_nNumFields = 1;
    g_DataMap.m_pDataDesc = &s_Rec;
}
