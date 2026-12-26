// src: FUN_3805e0 RTTI CBasePlayer
void FUN_b18d20(void*, int*);
class CMgr { public:
 virtual void V0();
 virtual void V1();
 virtual void V2();
 virtual void V3();
 virtual void V4();
 virtual void V5();
 virtual void V6();
 virtual void V7();
 virtual void V8();
 virtual void V9();
 virtual void V10();
 virtual void V11();
 virtual void V12();
 virtual void V13();
 virtual void V14();
 virtual void V15();
 virtual void V16();
 virtual void V17();
 virtual void V18();
 virtual void V19();
 virtual void V20();
 virtual void V21();
 virtual void V22();
 virtual void V23();
 virtual void V24();
 virtual void V25();
 virtual void V26();
 virtual void V27();
 virtual void V28(int);
};
extern CMgr* g_pMgr;
class CBasePlayer { public: void F(); };
void CBasePlayer::F() { int n; FUN_b18d20(this, &n); g_pMgr->V28(n - 1); }
