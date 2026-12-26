// flags: --profile valve --toolset 14.16 
// src: FUN_bdd280
struct CShutdownObj { ~CShutdownObj(); void* m_p; };
CShutdownObj* GetShutdownObj() { static CShutdownObj s; return &s; }
