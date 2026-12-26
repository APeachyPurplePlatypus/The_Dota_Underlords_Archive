// src: FUN_002390 (datamap with two typedescriptions: "box_mins" / "box_maxs"); template for the datadesc init family
// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// Record 0's 0x18-byte header (flags, member name, offset, count) stays uninitialised: the shipped code keeps it in static data.
// The assignment order in CFieldDesc reproduces the shipped store scheduling (found by order search).
struct CFieldDesc {
    CFieldDesc(int t, const char* pName, int nSize) {
        m_nType = t; m_p5 = 0; m_p0 = 0; m_p4 = 0; m_pName = pName; m_nSize = nSize; m_p3 = 0; m_nFlags = 0; m_p1 = 0; m_p2 = 0; m_flTol = 0.0f;
    }
    int m_nType; const char* m_pName; void* m_p0; void* m_p1; void* m_p2; int m_nSize; float m_flTol; void* m_p3; short m_nFlags; void* m_p4; void* m_p5;
};
struct CRecHead { CRecHead(char f, const char* n, int o, short c) { m_cFlags = f; m_pMember = n; m_nOffset = o; m_nCount = c; } char m_cFlags; const char* m_pMember; int m_nOffset; short m_nCount; };
struct CRec { CRec(char f, const char* m, int o, short c, int t, const char* n, int s) : m_Head(f, m, o, c), m_Desc(t, n, s) {} CRecHead m_Head; CFieldDesc m_Desc; };
struct CDescBlock {
    CDescBlock(const char* p, int n, char f, const char* m, int o, short c, const char* p2, int n2) : m_Desc(6, p, n), m_R1(f, m, o, c, 6, p2, n2) {}
    char m_Header[0x18]; CFieldDesc m_Desc; CRec m_R1;
};
struct CDataMap { void* m_pDataDesc; int m_nNumFields; void* m_pPad; void* m_pBaseMap; };
extern CDataMap g_DataMap; extern CDataMap g_BaseMap;
void FUN_002390() {
    g_DataMap.m_pBaseMap = &g_BaseMap;
    static CDescBlock s_Block("box_mins", 0xc, 3, "m_vBoxMaxs", 0x464, 1, "box_maxs", 0xc);
    g_DataMap.m_nNumFields = 2;
    g_DataMap.m_pDataDesc = &s_Block;
}
