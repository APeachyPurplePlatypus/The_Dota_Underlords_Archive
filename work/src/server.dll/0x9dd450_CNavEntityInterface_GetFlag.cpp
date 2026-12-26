// src: FUN_9dd450 RTTI CNavEntityInterface
class CEnt { public: char unk0[0x23f]; unsigned char m_b; };
static_assert(__builtin_offsetof(CEnt, m_b) == 0x23f, "layout");
class CNavEntityInterface { public: virtual void v0(); virtual void v1(); virtual CEnt* GetEnt(); int F(); };
int CNavEntityInterface::F() { CEnt* e = GetEnt(); return e ? e->m_b : -1; }
