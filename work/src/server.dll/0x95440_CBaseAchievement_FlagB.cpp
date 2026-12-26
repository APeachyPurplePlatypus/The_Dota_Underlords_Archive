// src: FUN_95440 RTTI CBaseAchievement
class CFl { public: virtual void V0(); virtual void V1(); virtual unsigned V2(); };
class CBaseAchievement { public:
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
 char unk8[8];
 CFl m_fl;
 void F();
};
static_assert(__builtin_offsetof(CBaseAchievement, m_fl) == 0x10, "layout");
void CBaseAchievement::F() { if (m_fl.V2() & 0x1000) V24(); }
