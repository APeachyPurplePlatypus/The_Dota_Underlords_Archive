// src: RTTI (.?AVCBeam@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBeam 0x6d8 [24 fields], base CBaseModelEntity 0x638);
//      public Source SDK game/shared/beam_shared.cpp (CBeam::CBeam);
//      calls CBaseModelEntity::CBaseModelEntity (server.dll:0x703570) and Vector::operator!= (server.dll:0x0b4970).
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/server_entities.h"

struct ResourceBinding_t;
class InfoForResourceTypeIMaterial2;

template <class T>
class CStrongHandle {
public:
    CStrongHandle() : m_pBinding(nullptr) {}
    const ResourceBinding_t* m_pBinding;
};

template <class Changer>
class CNetworkVectorBase {
public:
    CNetworkVectorBase() { m_Value.x = m_Value.y = m_Value.z = 0.0f; }
    CNetworkVectorBase(float ix, float iy, float iz) {
        m_Value.x = m_Value.y = m_Value.z = 0.0f;
        Init(ix, iy, iz);
    }

    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) {
        if (m_Value != Vector(ix, iy, iz)) {
            Changer::NetworkStateChanged(this);
            m_Value.Init(ix, iy, iz);
        }
    }

    Vector m_Value;
};

#define CNetworkVector(name)                                                                                     \
    class NetworkVar_##name {                                                                                    \
    public:                                                                                                      \
        static void NetworkStateChanged(void* pVar) {                                                            \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                        \
    };                                                                                                           \
    CNetworkVectorBase<NetworkVar_##name> name

class CBeam : public CBaseModelEntity {
public:
    typedef CBeam ThisClass;

    CBeam();

    CNetworkVar(float, m_flFrameRate);                                       // +0x638
    CNetworkVar(float, m_flHDRColorScale);                                   // +0x63c
    float m_flFireTime;                                                      // +0x640
    float m_flDamage;                                                        // +0x644
    CNetworkVar(uint8_t, m_nNumBeamEnts);                                    // +0x648
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hBaseMaterial;            // +0x650
    CStrongHandle<InfoForResourceTypeIMaterial2> m_nHaloIndex;               // +0x658
    CNetworkVar(int32_t, m_nBeamType);                                       // +0x660
    CNetworkVar(uint32_t, m_nBeamFlags);                                     // +0x664
    CBaseHandle m_hAttachEntity[10];                                         // +0x668
    uint8_t m_nAttachIndex[10];                                              // +0x690
    CNetworkVar(float, m_fWidth);                                            // +0x69c
    CNetworkVar(float, m_fEndWidth);                                         // +0x6a0
    CNetworkVar(float, m_fFadeLength);                                       // +0x6a4
    CNetworkVar(float, m_fHaloScale);                                        // +0x6a8
    CNetworkVar(float, m_fAmplitude);                                        // +0x6ac
    CNetworkVar(float, m_fStartFrame);                                       // +0x6b0
    CNetworkVar(float, m_fSpeed);                                            // +0x6b4
    CNetworkVar(float, m_flFrame);                                           // +0x6b8
    CNetworkVar(int32_t, m_nClipStyle);                                      // +0x6bc
    CNetworkVar(bool, m_bTurnedOff);                                         // +0x6c0
    CNetworkVector(m_vecEndPos);                                             // +0x6c4
    CBaseHandle m_hEndEntity;                                                // +0x6d0
    int32_t m_nDissolveType;                                                 // +0x6d4
};
static_assert(offsetof(CBeam, m_nNumBeamEnts) == 0x648, "CBeam::m_nNumBeamEnts");
static_assert(offsetof(CBeam, m_hBaseMaterial) == 0x650, "CBeam::m_hBaseMaterial");
static_assert(offsetof(CBeam, m_hAttachEntity) == 0x668, "CBeam::m_hAttachEntity");
static_assert(offsetof(CBeam, m_vecEndPos) == 0x6c4, "CBeam::m_vecEndPos");
static_assert(offsetof(CBeam, m_hEndEntity) == 0x6d0, "CBeam::m_hEndEntity");
static_assert(sizeof(CBeam) == 0x6d8, "CBeam size");

// server.dll:0x7f4170 (348 B)
CBeam::CBeam()
    : m_vecEndPos(0.0f, 0.0f, 0.0f) {
    m_flHDRColorScale = 1.0f;
    m_nDissolveType = -1;
}
