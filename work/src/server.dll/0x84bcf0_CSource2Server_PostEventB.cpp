// src: FUN_84bc80 RTTI CSource2Server (event-post wrapper, fmt unknown)
class CObj { public:
 virtual void V0();
 virtual void V1();
 virtual void V2();
 virtual void V3();
 virtual void V4();
 virtual bool Check();
};
class CMgr { public:
 virtual void M0();
 virtual void M1();
 virtual void M2();
 virtual void M3();
 virtual void M4();
 virtual void M5();
 virtual void M6();
 virtual void M7();
 virtual void M8();
 virtual void Post(void* a, const char* fmt, CObj* o, int n, void* x);
};
struct CGlobal { char unk0[0x20b8]; CMgr* m_pMgr; };
static_assert(__builtin_offsetof(CGlobal, m_pMgr) == 0x20b8, "layout");
extern CGlobal* g_p;
CGlobal* g_p;
extern const char g_fmt[];
const char g_fmt[] = "x";
class CSource2Server { public: void F(void* a, CObj* o, int n, void* x); };
void CSource2Server::F(void* a, CObj* o, int n, void* x) { if (o && o->Check()) g_p->m_pMgr->Post(a, g_fmt, o, n, x); }
