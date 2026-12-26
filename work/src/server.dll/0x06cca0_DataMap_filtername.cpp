// src: str "filtername" (FUN_06cca0); datamap with one typedescription_t built by a function-local static, base map linked first
// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
struct CFieldDesc {
    CFieldDesc(const char* pName, int nSize) {
        m_nType = 6;
        m_flTol = 0.0f;
        m_pName = pName;
        m_nSize = nSize;
        m_p0 = 0; m_p1 = 0; m_p2 = 0; m_p3 = 0; m_nFlags = 0;
        for (int i = 0; i < 16; i++) m_Tail[i] = 0;
    }
    int m_nType; const char* m_pName; void* m_p0; void* m_p1; void* m_p2; int m_nSize; float m_flTol; void* m_p3; short m_nFlags; char m_Tail[16];
};
struct CDescBlock { CDescBlock(const char* p, int n) : m_Desc(p, n) {} char m_Header[0x18]; CFieldDesc m_Desc; };
struct CDataMap { CFieldDesc* m_pDataDesc; int m_nNumFields; void* m_pPad; void* m_pBaseMap; };
extern CDataMap g_DataMap; extern CDataMap g_BaseMap;
void FUN_06cca0() {
    g_DataMap.m_pBaseMap = &g_BaseMap;
    static CDescBlock s_Block("filtername", 8);
    g_DataMap.m_nNumFields = 1;
    g_DataMap.m_pDataDesc = (CFieldDesc*)&s_Block;
}
