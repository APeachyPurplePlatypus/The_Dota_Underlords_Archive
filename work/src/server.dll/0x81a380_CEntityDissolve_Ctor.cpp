// src: RTTI (.?AVCEntityDissolve@@ in server.dll, vtable 0xf153b0);
//      schema (work/schemas/server.dll.json: CEntityDissolve 0x668 [10 fields], base CBaseModelEntity 0x638);
//      public Source SDK game/server/EntityDissolve.cpp (CEntityDissolve::CEntityDissolve);
//      calls CBaseModelEntity::CBaseModelEntity (server.dll:0x703570) and Vector::operator!= (server.dll:0x0b4970).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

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

class CEntityDissolve : public CBaseModelEntity {
public:
    typedef CEntityDissolve ThisClass;

    CEntityDissolve();

    CNetworkVar(float, m_flStartTime);          // +0x638
    CNetworkVar(float, m_flFadeInStart);        // +0x63c
    CNetworkVar(float, m_flFadeInLength);       // +0x640
    CNetworkVar(float, m_flFadeOutModelStart);  // +0x644
    CNetworkVar(float, m_flFadeOutModelLength); // +0x648
    CNetworkVar(float, m_flFadeOutStart);       // +0x64c
    CNetworkVar(float, m_flFadeOutLength);      // +0x650
    CNetworkVar(int32_t, m_nDissolveType);      // +0x654
    CNetworkVector(m_vDissolverOrigin);         // +0x658
    CNetworkVar(int32_t, m_nMagnitude);         // +0x664
};
static_assert(offsetof(CEntityDissolve, m_flStartTime) == 0x638, "CEntityDissolve::m_flStartTime");
static_assert(offsetof(CEntityDissolve, m_vDissolverOrigin) == 0x658, "CEntityDissolve::m_vDissolverOrigin");
static_assert(offsetof(CEntityDissolve, m_nMagnitude) == 0x664, "CEntityDissolve::m_nMagnitude");
static_assert(sizeof(CEntityDissolve) == 0x668, "CEntityDissolve size");

// server.dll:0x81a380 (281 B)
CEntityDissolve::CEntityDissolve()
    : m_vDissolverOrigin(0.0f, 0.0f, 0.0f) {
    m_flStartTime = 0.0f;
    m_nMagnitude = 250;
}
