// src: RTTI (.?AVCDACCameraManager@@ in client.dll:0x63aff0, 66 B)
//      calls CBaseCameraManager base method at client.dll:0x817e70; virtual slot 30 (+0xf0) returns camera params/setup.

#include <stddef.h>
#include <stdint.h>

struct DACCameraParams_t {
    uint8_t m_Opaque00[0x50]; // +0x00..+0x50 // RULE-EXCEPTION: filler-member, opaque camera params before m_flFOV (+0x50)
    float m_flFOV;            // +0x50
};
static_assert(offsetof(DACCameraParams_t, m_flFOV) == 0x50, "DACCameraParams_t::m_flFOV");

class CBaseCameraManager {
public:
    virtual ~CBaseCameraManager();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29();
    virtual DACCameraParams_t* GetCameraParams(); // slot 30 (+0xf0)

    void ResetBase(); // src: client.dll:0x817e70 (engine CBaseCameraManager)
};

class CDACCameraManagerReset : public CBaseCameraManager {
public:
    uint8_t m_Opaque08[0x11c]; // +0x08..+0x124 // RULE-EXCEPTION: filler-member, opaque camera manager state before +0x124
    float m_flOverrideValue;   // +0x124

    // src: guess - resets +0x124 to -1.0f, invokes base method (0x817e70), and sets params FOV to 10.0f (client.dll:0x63aff0)
    void ResetFOV();
};
static_assert(offsetof(CDACCameraManagerReset, m_flOverrideValue) == 0x124, "CDACCameraManagerReset::m_flOverrideValue");

void CDACCameraManagerReset::ResetFOV() {
    if (m_flOverrideValue != -1.0f) {
        m_flOverrideValue = -1.0f;
    }
    CBaseCameraManager::ResetBase();
    GetCameraParams()->m_flFOV = 10.0f;
}
