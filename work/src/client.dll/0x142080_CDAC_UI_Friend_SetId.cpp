// src: RTTI CDAC_UI_Friend (FUN_142080: m_id setter, calls changed handler)
#include <cstdint>
struct CFriend { char unk0[0x20]; uint64_t m_id; void Changed(); bool SetId(const uint64_t* v); };
static_assert(__builtin_offsetof(CFriend, m_id) == 0x20, "layout");
bool CFriend::SetId(const uint64_t* v) { if (m_id != *v) { m_id = *v; Changed(); return true; } return false; }
