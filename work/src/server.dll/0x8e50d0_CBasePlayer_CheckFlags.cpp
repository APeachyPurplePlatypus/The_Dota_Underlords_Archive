// src: FUN_8e50d0 RTTI CBasePlayer
class CO { public:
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
 virtual int V18();
};
class CBasePlayer { public: bool F(CO* o, int mask); };
bool CBasePlayer::F(CO* o, int mask) { if (o) { int f = o->V18(); if ((f & 0xf) && (f & mask) == mask) return true; } return false; }
