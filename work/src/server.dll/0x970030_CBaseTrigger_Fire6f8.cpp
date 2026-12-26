// src: FUN_970030 RTTI CBaseTrigger
class IMemAlloc { public: virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void Free(unsigned long long); };
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
struct Res { unsigned long long v; union { unsigned int w; struct { unsigned short x; unsigned char f; unsigned char g; }; }; };
void FUN_b34c20(void* sub, void* a, void* self, Res* out, float z);
class CBaseTrigger { public: char unk0[0x6f8]; char m_sub[0x50]; void F(void* a); };
static_assert(__builtin_offsetof(CBaseTrigger, m_sub) == 0x6f8, "layout");
void CBaseTrigger::F(void* a) { Res r; r.w = 0; r.v = 0; FUN_b34c20(m_sub, a, this, &r, 0.0f); if (r.f & 1) g_pMemAlloc->Free(r.v); }
