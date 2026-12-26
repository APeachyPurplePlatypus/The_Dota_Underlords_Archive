// flags: --profile valve --toolset 14.16
// src: FUN_002a40 (file-scope holder of a function-local static)
struct CRef { CRef(bool bFlag); ~CRef(); void* m_pRef; };
struct CHolder {
	CHolder() { static CRef s_Ref( true ); m_pRef = &s_Ref; }
	~CHolder();
	CRef* m_pRef;
};
CHolder g_Holder;
