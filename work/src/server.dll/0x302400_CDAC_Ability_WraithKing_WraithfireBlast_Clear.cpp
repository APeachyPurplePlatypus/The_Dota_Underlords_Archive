// src: RTTI CDAC_Ability_WraithKing_WraithfireBlast (FUN_302400)
#include <cstdint>
struct M5 { char unk0[0x538]; uint32_t h; };
static_assert(__builtin_offsetof(M5, h) == 0x538, "layout");
struct Sys; extern Sys* g_pSys; void Release(Sys*, uint32_t, bool);
struct M5b : M5 { void Clear(); };
void M5b::Clear() { Release(g_pSys, h, true); h = 0xFFFFFFFF; }
