// FUN_064520 family (server.dll): file-scope dynamic initializers that construct one
// static named registration object and tail-call atexit with its destructor.
// src: str "skel_constraints_enable"
class CRegD1 { public: CRegD1(const char* pszName); ~CRegD1(); };
class CRegD2 { public: CRegD2(const char* pszName); ~CRegD2(); };
class CRegD3 { public: CRegD3(const char* pszName); ~CRegD3(); };
class CRegD4 { public: CRegD4(const char* pszName, const void* pData); ~CRegD4(); };
class CRegE1 { public: CRegE1(int a, int b, int c); ~CRegE1(); };

static CRegD1 g_skel_constraints_enable("skel_constraints_enable");
static CRegD2 g_Unknown("Unknown");
static CRegD3 g_Game("Game");
static CRegD4 g_NoName(0, 0);
static CRegE1 g_E1(0, 0, 0x10);
