// src: RTTI (.?AVCPointVelocitySensor@@ in server.dll),
//      schema (work/schemas/server.dll.json: CPointVelocitySensor 0x488, m_hTargetEntity +0x440, m_vecAxis +0x444, m_bEnabled +0x450, base CPointEntity),
//      public Source SDK 2013 game/server/point_velocitysensor.cpp CPointVelocitySensor::InputEnable,
//      disasm server.dll:0x9143b0..0x91445b (171 B across 3 CHAININFO chunks).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entity_handle_lookup.h"

struct inputdata_t;

class CPointVelocitySensor : public CPointEntity {
public:
    // src: public Source SDK CPointVelocitySensor::InputEnable (server.dll:0x9143b0, 171 B)
    void InputEnable(inputdata_t& inputdata);

    CBaseHandle m_hTargetEntity; // +0x440
    Vector m_vecAxis;            // +0x444
    bool m_bEnabled;             // +0x450
    float m_fPrevVelocity;       // +0x454
    float m_flAvgInterval;       // +0x458
};
static_assert(offsetof(CPointVelocitySensor, m_hTargetEntity) == 0x440, "CPointVelocitySensor::m_hTargetEntity");
static_assert(offsetof(CPointVelocitySensor, m_bEnabled) == 0x450, "CPointVelocitySensor::m_bEnabled");

void CPointVelocitySensor::InputEnable(inputdata_t& inputdata) {
    (void)inputdata;
    if (!m_bEnabled) {
        m_bEnabled = true;
        if (HandleIdentity(g_pEntityList, m_hTargetEntity) != nullptr) {
            SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
        }
    }
}
