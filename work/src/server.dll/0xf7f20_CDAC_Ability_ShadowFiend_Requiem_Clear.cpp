// src: RTTI CDAC_Ability_ShadowFiend_Requiem (FUN_f7f20)
#include <cstdint>
struct Sys; extern Sys* g_pSys; void Release(Sys*, uint32_t, bool);
struct M { char pad[0x5c8]; unsigned h; void Clear(); };
void M::Clear() { if (h != 0xFFFFFFFF) Release(g_pSys, h, true); h = 0xFFFFFFFF; }
