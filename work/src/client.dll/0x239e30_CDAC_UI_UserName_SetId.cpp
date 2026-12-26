// src: RTTI CDAC_UI_UserName (FUN_239e30)
#include <cstdint>
struct U { char unk0[0x20]; uint64_t id; void Notify(const char*, uint32_t); bool Set(const uint64_t* v); };
static_assert(__builtin_offsetof(U, id) == 0x20, "layout");
bool U::Set(const uint64_t* v) { if (id != *v) { id = *v; Notify("user_account_id", (uint32_t)*v); return true; } return false; }
