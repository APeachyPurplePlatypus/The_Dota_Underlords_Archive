// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: FUN_436990
class Vector { public: Vector() {} Vector& operator=( const Vector &v ) { x = v.x; y = v.y; z = v.z; return *this; } float x, y, z; };
struct CHelper { char pad[0x114]; Vector m_vecPos; };
struct CEntity { char pad[0x1a0]; CHelper *m_pHelper; };
void UpdateHelper( CHelper *p );
Vector *GetHelperPosCopy( CEntity *pEnt ) { static Vector s_vec; CHelper *p = pEnt->m_pHelper; UpdateHelper( p ); Vector v = p->m_vecPos; s_vec = v; return &s_vec; }
