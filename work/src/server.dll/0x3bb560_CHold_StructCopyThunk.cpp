// src: FUN_003bb560 / FUN_0043de40 (struct-copy thunks, 12-byte value)
struct Vec3 { float x, y, z; };
struct Sub { Vec3 *Get(Vec3 *out, void *a, Vec3 in); };
struct CHold1 { char unk0[0x1c0]; Sub m_s; Vec3 *Get(Vec3 *out, void *a, Vec3 in); };
static_assert(__builtin_offsetof(CHold1, m_s) == 0x1c0, "layout");
struct CHold2 { char unk0[0x5f0]; Sub m_s; Vec3 *Get(Vec3 *out, void *a, Vec3 in); };
static_assert(__builtin_offsetof(CHold2, m_s) == 0x5f0, "layout");
Vec3 *CHold1::Get(Vec3 *out, void *a, Vec3 in) { m_s.Get(out, a, in); return out; }
Vec3 *CHold2::Get(Vec3 *out, void *a, Vec3 in) { m_s.Get(out, a, in); return out; }
