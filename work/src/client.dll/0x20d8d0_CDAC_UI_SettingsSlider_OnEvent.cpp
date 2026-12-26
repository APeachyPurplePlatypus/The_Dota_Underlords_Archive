// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: RTTI CDAC_UI_SettingsSlider (FUN_20d8d0), str "onvaluechanged"
struct CPanelSymbol { CPanelSymbol( const char *pszName ); unsigned short m_nID; };
struct CDAC_UI_SettingsSlider {
	bool DispatchEvent( const CPanelSymbol &sym );
	bool OnEvent( const CPanelSymbol &sym );
};
bool CDAC_UI_SettingsSlider::OnEvent( const CPanelSymbol &sym )
{
	static CPanelSymbol s_symValueChanged( "onvaluechanged" );
	if ( sym.m_nID == s_symValueChanged.m_nID )
		return true;
	CPanelSymbol local = sym;
	return DispatchEvent( local );
}
