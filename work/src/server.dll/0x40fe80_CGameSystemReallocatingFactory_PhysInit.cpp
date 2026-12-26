// src: RTTI CGameSystemReallocatingCGameSystemReallocatingFactorytory<CPhysicsGameSystem,...> (Init-style virtual: g_pX->vfn[0x90]()->vfn[0x68]())
#define S(n) virtual void s##n();
class IPhysObj { public: S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) virtual void Fn68(); };
class IPhysSystem { public: S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) virtual IPhysObj* Get90(); };
extern IPhysSystem* g_pPhys;
template <class T> class CGameSystemReallocatingFactory { public: virtual bool Init(); };
template <class T> bool CGameSystemReallocatingFactory<T>::Init() { g_pPhys->Get90()->Fn68(); return true; }
class X {};
template class CGameSystemReallocatingFactory<X>;
