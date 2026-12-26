// FUN_051ef0 family (server.dll): file-scope dynamic initializers constructing a static
// lock / registration object and tail-calling atexit with its destructor.
// src: RTTI CThreadMutex (tier0 import)
#include "../../include/source2/tier0_threadtools.h"
class CThreadRWLock_FastRead {
public:
    __declspec(dllimport) CThreadRWLock_FastRead(bool bEnable);
    ~CThreadRWLock_FastRead();
};
class CRegF1 { public: CRegF1(int a, int b, int c); ~CRegF1(); };
class CRegF2 { public: CRegF2(const void* p, int a, int b); ~CRegF2(); };
class CRegF3 { public: CRegF3(int a); ~CRegF3(); };
extern const char g_szF2[];

static CThreadMutex g_Mutex;
static CThreadRWLock_FastRead g_Lock(true);
static CRegF1 g_F1(0, 0x10, 0);
static CRegF2 g_F2(g_szF2, 11, 1);
static CRegF3 g_F3(2);
