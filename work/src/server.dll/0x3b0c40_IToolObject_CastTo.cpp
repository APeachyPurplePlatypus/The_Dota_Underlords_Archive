// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: str "const unsigned int __cdecl IToolObject::MyTypeID(void)" (FUN_3b0c40)
unsigned int HashFuncSig( const char *psz );
struct IToolObject {
	static const unsigned int MyTypeID() { static const unsigned int s_nID = HashFuncSig( __FUNCSIG__ ); return s_nID; }
	IToolObject *CastTo( unsigned int nID ) { return nID == MyTypeID() ? this : 0; }
};
IToolObject *IToolObject_CastTo( IToolObject *p, unsigned int nID ) { return p->CastTo( nID ); }
