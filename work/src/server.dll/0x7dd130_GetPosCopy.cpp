// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: FUN_7dd130
class Vector { public: Vector() {} Vector& operator=( const Vector &v ) { x = v.x; y = v.y; z = v.z; return *this; } float x, y, z; };
struct CEntity { char pad[0x418]; Vector m_vecPos; };
Vector *GetPosCopy( CEntity *pEnt ) { Vector v = pEnt->m_vecPos; static Vector s_vec; s_vec = v; return &s_vec; }
