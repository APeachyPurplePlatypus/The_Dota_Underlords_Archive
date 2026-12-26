// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: RTTI CBaseCombatWeapon (FUN_7cb400)
class Vector { public: Vector( float x, float y, float z ) : x( x ), y( y ), z( z ) {} float x, y, z; };
const Vector &GetWeaponVecDefault() { static Vector s( 0.13053f, 0.13053f, 0.13053f ); return s; }
