// flags: --profile valve --toolset 14.16
// src: RTTI CSlottedSlider@panorama (FUN_b736d0), str "onvaluechanged"
struct CPanelSymbol { CPanelSymbol( const char *pszName ); unsigned short m_nID; };
struct CSlottedSlider {
	bool DispatchEvent( const CPanelSymbol &sym );
	bool OnEvent( const CPanelSymbol &sym );
};
bool CSlottedSlider::OnEvent( const CPanelSymbol &sym )
{
	static CPanelSymbol s_symValueChanged( "onvaluechanged" );
	if ( sym.m_nID == s_symValueChanged.m_nID )
		return true;
	CPanelSymbol local = sym;
	return DispatchEvent( local );
}
