// src: RTTI CDAC_Item_TranquilBoots (FUN_2375a0)
struct KV { void SetInt(const char*, int); };
struct Vec { int n; int pad; int* p; };
static __forceinline int Lv(const Vec& v, int level) {
    if (v.n == 0) return 0;
    int l = level;
    if (level - 1 >= v.n - 1) l = v.n;
    return v.p[l - 1 < 0 ? 0 : l - 1];
}
struct M { char pad[0x488]; int level; char pad2[0xec]; Vec a; char pad3[0x8]; Vec b; void Fill(KV* kv); };
void M::Fill(KV* kv) { kv->SetInt("movement_speed", Lv(a, level)); kv->SetInt("health_regen", Lv(b, level)); }
