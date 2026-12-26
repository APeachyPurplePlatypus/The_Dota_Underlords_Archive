// src: str "C_BodyComponentBaseAnimatingOverlay" (FUN_5fb0b0): lazily built component type-info record, GUID derived from the class name.
// guess: CGuid/CComponentTypeInfo field meanings (d1 constant per class, d2/d3 folded name hashes via 0xbdf2c0 / MurmurHash2 seed 0x3501a674).
// guess: the d4 table copy loop is the shipped byte-wise copy (default assignment and memcpy give 279/319 B); toolset 14.16 with /d2OptimizeMagicStatics-.
#include <stdint.h>
uint32_t HashName(const char* s);               // 0xbdf2c0
uint32_t MurmurHash2(const char* s, uint32_t seed); // 0xbdf690
static inline uint16_t Fold(uint32_t h) { return (uint16_t)(h >> 16) ^ (uint16_t)h; }
struct CGuidTail { uint8_t b[8]; };
struct CGuid { uint32_t d1; uint16_t d2; uint16_t d3; uint8_t d4[8];
    CGuid() {}
    CGuid(const char* n) {
        d1 = 0x56f6863du; d2 = Fold(HashName(n)); d3 = Fold(MurmurHash2(n, 0x3501a674u));
        static const CGuidTail k = {{0xa4,0x15,0xb5,0x59,0xa0,0xab,0x83,0x62}};
        for (int i = 0; i < 8; i++) d4[i] = k.b[i];
    }
    CGuid& operator=(const CGuid& o) { d1 = o.d1; d2 = o.d2; d3 = o.d3; for (int i = 0; i < 8; i++) d4[i] = o.d4[i]; return *this; } };
struct CComponentTypeInfo {
    CGuid m_Guid;
    const char* m_pName;
    const char* m_pClassName;
    const char* m_pReferencedName;
    const char* m_pReferencedPtrName;
    int m_nField30;
    int m_nField34;
};
static CComponentTypeInfo g_Info;
CComponentTypeInfo* FUN_5fb0b0() {
    if (!g_Info.m_pName) {
        static CGuid s_guid("C_BodyComponentBaseAnimatingOverlay");
        g_Info.m_Guid = s_guid;
        g_Info.m_pName = "C_BodyComponentBaseAnimatingOverlay" + 1;
        g_Info.m_pClassName = "C_BodyComponentBaseAnimatingOverlay";
        g_Info.m_pReferencedName = "C_BodyComponentBaseAnimatingOverlayReferenced";
        g_Info.m_pReferencedPtrName = "C_BodyComponentBaseAnimatingOverlayReferencedPtr";
        g_Info.m_nField30 = -1;
        g_Info.m_nField34 = 2;
    }
    return &g_Info;
}
