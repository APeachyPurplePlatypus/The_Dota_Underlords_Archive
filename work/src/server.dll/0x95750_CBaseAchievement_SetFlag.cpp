// src: FUN_95750 RTTI CBaseAchievement
class CP { public:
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
 virtual void V12(bool, int);
};
class CBaseAchievement { public: char unk0[0x98]; CP* m_p; int m_n; int unka4; bool m_v; void F(bool v); };
static_assert(__builtin_offsetof(CBaseAchievement, m_p) == 0x98, "layout");
static_assert(__builtin_offsetof(CBaseAchievement, m_n) == 0xa0, "layout");
static_assert(__builtin_offsetof(CBaseAchievement, m_v) == 0xa8, "layout");
void CBaseAchievement::F(bool v) { if (m_v != v) m_p->V12(true, m_n); m_v = v; }
