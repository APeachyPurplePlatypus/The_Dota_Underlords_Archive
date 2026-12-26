// src: FUN_6ebaa0 RTTI CGameParticleManagerSystem
class CObj { public: virtual ~CObj(); };
class CGameParticleManagerSystem { public: void* a; void* b; void* c; CObj* m_p; void F(); };
void CGameParticleManagerSystem::F() { delete m_p; m_p = 0; }
