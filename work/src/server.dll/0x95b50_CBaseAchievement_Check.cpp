// src: FUN_95b50 RTTI CBaseAchievement
class CBaseAchievement { public: virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
 virtual int V4(); virtual bool V5();
 char unk8[0xc]; unsigned char m_fl; bool F(); };
static_assert(__builtin_offsetof(CBaseAchievement, m_fl) == 0x14, "layout");
bool CBaseAchievement::F() { if (((unsigned)(m_fl & 0x40) > 0u) && V4() > 0 && !V5()) return true; return false; }
