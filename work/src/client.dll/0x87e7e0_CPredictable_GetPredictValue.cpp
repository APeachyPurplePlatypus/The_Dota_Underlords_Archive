// src: str "sv_client_predict" (FUN_87e7e0); toolset 14.0 -- /d2OptimizeMagicStatics-
struct ConVarImpl { char pad[0x54]; float m_fValue; int m_nValue; };
struct ConVarRef { ConVarRef( const char *pszName ); ~ConVarRef(); bool IsValid() const; void *m_pad; ConVarImpl *m_pConVar; };
extern bool g_bPredictionDisabled;
struct CPredictable { char pad[0x38]; ConVarImpl *m_pLocalVar; float GetPredictValue(); };
float CPredictable::GetPredictValue()
{
	if ( g_bPredictionDisabled )
		return 0.0f;
	static ConVarRef sv_client_predict( "sv_client_predict" );
	ConVarImpl *p = ( sv_client_predict.IsValid() && sv_client_predict.m_pConVar->m_nValue != -1 ) ? sv_client_predict.m_pConVar : m_pLocalVar;
	return p->m_fValue;
}
