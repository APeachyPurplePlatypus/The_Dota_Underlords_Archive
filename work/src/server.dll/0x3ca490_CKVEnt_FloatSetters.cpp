// src: FUN_003ca490 / FUN_003cad10 / FUN_003ca6d0 family (keyvalue setters with network-state notify and dirty flag)
#include <cstdint>
struct CNetState { virtual void Notify0(int off, int idx, int pk); };
struct KV { char pad[0x10]; union { float f; double d; int32_t i; }; uint16_t type; };
union Slot { float f; int32_t i; };
struct CKVEnt { char pad0[0x440]; CNetState m_net; Slot m_slot[23]; uint32_t m_nDirty; };
template<int I, uint32_t FL> void SetF(CKVEnt* p, const KV* v) {
    if (FL) p->m_nDirty |= FL;
    float x = v->type == 0x22 ? (float)v->d : v->f;
    if (x != p->m_slot[I].f) { p->m_net.Notify0(0x8 + I*4, -1, 0xffff); p->m_slot[I].f = x; }
}
template<int I, uint32_t FL> void SetI(CKVEnt* p, const KV* v) {
    if (FL) p->m_nDirty |= FL;
    int32_t x = v->i;
    if (x != p->m_slot[I].i) { p->m_net.Notify0(0x8 + I*4, -1, 0xffff); p->m_slot[I].i = x; }
}
template<int I, uint32_t FL> void SetFI(CKVEnt* p, const KV* v) {
    if (FL) p->m_nDirty |= FL;
    int n = v->type == 1 ? (int)v->f : v->type == 0x22 ? (int)v->d : v->i;
    float x = (float)n;
    if (x != p->m_slot[I].f) { p->m_net.Notify0(0x8 + I*4, -1, 0xffff); p->m_slot[I].f = x; }
}
void* g_tab[] = { (void*)SetF<7,0>, (void*)SetF<8,0>, (void*)SetF<10,0>, (void*)SetFI<9,0>, (void*)SetF<15,4>, (void*)SetF<16,8>, (void*)SetF<17,16>, (void*)SetF<13,0>, (void*)SetF<14,32> };
