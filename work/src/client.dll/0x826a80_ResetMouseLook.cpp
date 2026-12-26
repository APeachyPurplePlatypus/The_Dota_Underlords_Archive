// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: str "cl_mouselook" (FUN_826a80)
struct ConVarImpl { char pad[0x58]; int m_nValue; };
struct ConVarRef { ConVarRef( const char *pszName ); void *m_pad; ConVarImpl *m_pConVar; };
extern bool g_bMouseLookLocked;
extern float g_flMouseLookDelta;
void ResetMouseLook()
{
	static ConVarRef cl_mouselook( "cl_mouselook" );
	if ( cl_mouselook.m_pConVar->m_nValue == 0 && !g_bMouseLookLocked )
		g_flMouseLookDelta = 0.0f;
}
