// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: RTTI CDACViewRender (FUN_6cf2b0), str "r_farz"
struct ConVarImpl { char pad[0x54]; float m_fValue; };
struct ConVarRef { ConVarRef( const char *pszName ); ~ConVarRef(); void *m_pad; ConVarImpl *m_pConVar; };
struct IRenderTarget {
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void SetFarZ( float fFarZ );
};
IRenderTarget *GetRenderTarget( int nIndex );
void CDACViewRender_UpdateFarZ()
{
	static ConVarRef r_farz( "r_farz" );
	float flFarZ = r_farz.m_pConVar->m_fValue;
	if ( !( flFarZ >= 1.0f ) )
		GetRenderTarget( -1 )->SetFarZ( 2500.0f );
}
