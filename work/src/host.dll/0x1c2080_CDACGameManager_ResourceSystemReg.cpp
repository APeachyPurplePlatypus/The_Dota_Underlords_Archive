// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: RTTI CDACGameManager (FUN_1c2080)
struct InterfaceReg { InterfaceReg() : m_pName( "resourcesystem" ), m_pInterface( "ResourceSystem013" ), m_pNext( 0 ), m_pPrev( 0 ) {} const char *m_pName; const char *m_pInterface; void *m_pNext; void *m_pPrev; };
InterfaceReg *GetResourceSystemReg() { static InterfaceReg s; return &s; }
