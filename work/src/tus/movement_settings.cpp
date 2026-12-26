// server.dll:0xba3050 (72 B): the defaults; 0xba3290 (653 B): reads the "MovementSettings" block of a model; every member name is a key string of the function
// src: the key strings; the shape of the readers is that of the KV3 transfer loaders (CKV3TransferValHelper of the mac build)
#include "source2/mathlib_types.h"
#include "source2/color.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_load.h"
#include "source2/movement_settings.h"

template <> struct CKV3TransferValHelper<VectorAligned, void> {
    static void LoadValue(CKV3TransferLoadContext*, VectorAligned& out, const KeyValues3* pValue) { KV3_ReadFloats(pValue, 3, out.m_Value.m128_f32); }
};
template <> struct CKV3TransferValHelper<MovementSpeed_t, void> : KV3LoadStructHelper<MovementSpeed_t> {};

// Unlike the members of an entry, a setting that is not in the file keeps its default
template <class T>
inline void LoadMember(CKV3TransferLoadContext* pContext, uint32_t nHash, const char* pszName, T& out) {
    int32_t nIndex = -1;
    CKV3MemberName name(nHash, pszName);
    if (const KeyValues3* pValue = reinterpret_cast<KeyValues3*>(pContext->m_pRoot)->FindMember(name, &nIndex))
        CKV3TransferValHelper<T>::LoadValue(pContext, out, pValue);
}

inline void MovementSpeed_t::KV3TransferLoad(CKV3TransferLoadContext* pContext) {
    KV3Load_Member(pContext, CKV3MemberName(0x70e8f456, "name"), m_sName);
    KV3Load_Member(pContext, CKV3MemberName(0x7dd532ad, "speed"), m_flSpeed);
}

MovementSettings_t::MovementSettings_t()
    : m_flRunSpeed(150.0f),
      m_flWalkSpeed(75.0f),
      m_flMaxSpringTension(100.0f),
      m_flSpringConstant(10.0f),
      m_bUseSmoothPaths(true),
      m_bUseMotionDamping(false),
      m_flSharpStartAngle(180.0f),
      m_vTraceScale(g_vDefaultTraceScale) {}

void MovementSettings_t::KV3TransferLoad(CKV3TransferLoadContext* pContext) {
    LoadMember(pContext, 0x70e8f456, "name", m_sName);
    LoadMember(pContext, 0xa6305205, "speeds", m_Speeds);
    LoadMember(pContext, 0x6d6d551c, "runspeed", m_flRunSpeed);
    LoadMember(pContext, 0xd198489b, "walkspeed", m_flWalkSpeed);
    LoadMember(pContext, 0xbee4ea0c, "maxSpringTension", m_flMaxSpringTension);
    LoadMember(pContext, 0x6ada5d23, "springConstant", m_flSpringConstant);
    LoadMember(pContext, 0x7c978f5d, "useSmoothPaths", m_bUseSmoothPaths);
    LoadMember(pContext, 0x3cf4a202, "useMotionDamping", m_bUseMotionDamping);
    LoadMember(pContext, 0x268f560f, "sharpStartAngle", m_flSharpStartAngle);
    LoadMember(pContext, 0x91806caa, "m_vTraceScale", m_vTraceScale);
}
