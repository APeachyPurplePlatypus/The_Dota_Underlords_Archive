// src: str "CScriptComponent" (FUN_b3ca70): lazily built component type-info record, GUID derived from the class name (d1 is static data 0x8e0e30af).
// guess: CGuid/CComponentTypeInfo field meanings; 16-byte aligned record copied with the default struct copy; toolset 14.16, no flags (init body out of line).
#include <stdint.h>
uint32_t HashName(const char* s);
uint32_t MurmurHash2(const char* s, uint32_t seed);
static inline uint16_t Fold(uint32_t h) { return (uint16_t)(h >> 16) ^ (uint16_t)h; }
struct CGuid { uint32_t d1; uint16_t d2; uint16_t d3; uint8_t d4[8]; };
struct CComponentTypeInfo { CGuid m_Guid; const char* m_pName; const char* m_pClassName; const char* m_pReferencedName; const char* m_pReferencedPtrName; int m_nField30; int m_nField34; };
__declspec(align(16)) static CComponentTypeInfo g_Info;
CComponentTypeInfo* FUN_b3ca70() {
    if (!g_Info.m_pName) {
        static CGuid s_guid = { 0x8e0e30afu, Fold(HashName("CScriptComponent")), Fold(MurmurHash2("CScriptComponent", 0x3501a674u)), {0xa4,0x15,0xb5,0x59,0xa0,0xab,0x83,0x62} };
        g_Info.m_Guid = s_guid;
        g_Info.m_pName = "CScriptComponent" + 1;
        g_Info.m_pClassName = "CScriptComponent";
        g_Info.m_pReferencedName = "CScriptComponentReferenced";
        g_Info.m_pReferencedPtrName = "CScriptComponentReferencedPtr";
        g_Info.m_nField30 = -1;
        g_Info.m_nField34 = 2;
    }
    return &g_Info;
}
