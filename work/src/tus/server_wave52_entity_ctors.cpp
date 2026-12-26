// src: RTTI (.?AUTonemapParameters_t@@, .?AVCFogController@@, .?AVCMaterialModifyControl@@)
// Server entity and fog/tonemap parameter constructors using Source 2 CNetworkVar (GAME_DLL).
// Matches:
//   server.dll:0x3df3b0  TonemapParameters_t::TonemapParameters_t (264 B)
//   server.dll:0x3ca160  CFogController::CFogController (261 B)
//   server.dll:0x88f880  CMaterialModifyControl::CMaterialModifyControl (217 B)
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/networkvar.h"

// -------------------------------------------------------------------------
// TonemapParameters_t::TonemapParameters_t (server.dll:0x3df3b0, 264 B)
// -------------------------------------------------------------------------
struct TonemapParameters_t {
    typedef TonemapParameters_t ThisClass;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex);

    CNetworkVar(float, m_flAutoExposureMin);
    CNetworkVar(float, m_flAutoExposureMax);
    CNetworkVar(float, m_flTonemapPercentTarget);
    CNetworkVar(float, m_flTonemapPercentBrightPixels);
    CNetworkVar(float, m_flTonemapMinAvgLum);
    CNetworkVar(float, m_flExposureAdaptationSpeedUp);
    CNetworkVar(float, m_flExposureAdaptationSpeedDown);
    CNetworkVar(float, m_flTonemapEVSmoothingRange);

    TonemapParameters_t();
};
static_assert(offsetof(TonemapParameters_t, m_flAutoExposureMin) == 0x08, "m_flAutoExposureMin offset");
static_assert(offsetof(TonemapParameters_t, m_flTonemapEVSmoothingRange) == 0x24, "m_flTonemapEVSmoothingRange offset");

TonemapParameters_t::TonemapParameters_t()
    : m_flAutoExposureMin(-1.0f),
      m_flAutoExposureMax(-1.0f),
      m_flTonemapPercentTarget(1.0f),
      m_flTonemapPercentBrightPixels(-1.0f),
      m_flTonemapMinAvgLum(-1.0f),
      m_flExposureAdaptationSpeedUp(-1.0f),
      m_flExposureAdaptationSpeedDown(-1.0f),
      m_flTonemapEVSmoothingRange(-1.0f) {}

// -------------------------------------------------------------------------
// Shared CBaseEntity base layout (0x440 bytes; NetworkStateChanged at slot 20)
// -------------------------------------------------------------------------
class CBaseEntityNetBase {
public:
    virtual void OnEntitySlot00();
    virtual void OnEntitySlot01();
    virtual void OnEntitySlot02();
    virtual void OnEntitySlot03();
    virtual void OnEntitySlot04();
    virtual void OnEntitySlot05();
    virtual void OnEntitySlot06();
    virtual void OnEntitySlot07();
    virtual void OnEntitySlot08();
    virtual void OnEntitySlot09();
    virtual void OnEntitySlot10();
    virtual void OnEntitySlot11();
    virtual void OnEntitySlot12();
    virtual void OnEntitySlot13();
    virtual void OnEntitySlot14();
    virtual void OnEntitySlot15();
    virtual void OnEntitySlot16();
    virtual void OnEntitySlot17();
    virtual void OnEntitySlot18();
    virtual void OnEntitySlot19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex);

    CBaseEntityNetBase();
    uint64_t m_aBaseEntityStorage[135];
};
static_assert(sizeof(CBaseEntityNetBase) == 0x440, "CBaseEntityNetBase size");

// -------------------------------------------------------------------------
// CFogController::CFogController (server.dll:0x3ca160, 261 B)
// -------------------------------------------------------------------------
struct fogparams_t {
    typedef fogparams_t ThisClass;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex);
    fogparams_t();

    uint64_t m_aDirAndColors[5];
    CNetworkVar(float, maxdensity);
    float m_flStartLerpTo;
    CNetworkVar(float, maxdensitylerpto);
    uint8_t m_aLerpParams[0x1c];
    CNetworkVar(uint8_t, enable);
    uint8_t m_bNoReflectionFog;
    CNetworkVar(uint8_t, blend);
    uint8_t m_aTrailingFlags[5];
};
static_assert(offsetof(fogparams_t, maxdensity) == 0x30, "fogparams_t::maxdensity");
static_assert(offsetof(fogparams_t, maxdensitylerpto) == 0x38, "fogparams_t::maxdensitylerpto");
static_assert(offsetof(fogparams_t, enable) == 0x58, "fogparams_t::enable");
static_assert(offsetof(fogparams_t, blend) == 0x5a, "fogparams_t::blend");
static_assert(sizeof(fogparams_t) == 0x60, "fogparams_t size");

class CFogController : public CBaseEntityNetBase {
public:
    class NetworkVar_m_fog : public fogparams_t {
    public:
        void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) override;
    };

    CFogController();
    NetworkVar_m_fog m_fog;
};
static_assert(offsetof(CFogController, m_fog) == 0x440, "CFogController::m_fog");

CFogController::CFogController() {
    m_fog.enable = 0;
    m_fog.maxdensity = 1.0f;
    m_fog.maxdensitylerpto = 1.0f;
    m_fog.blend = 0;
}

// -------------------------------------------------------------------------
// CMaterialModifyControl::CMaterialModifyControl (server.dll:0x88f880, 217 B)
// -------------------------------------------------------------------------
class CMaterialModifyControl : public CBaseEntityNetBase {
public:
    typedef CMaterialModifyControl ThisClass;
    CMaterialModifyControl();

    uint64_t m_aMaterialStrings[0x60];
    CNetworkVar(int32_t, m_nModifyMode);
    CNetworkVar(int32_t, m_nFrameStart);
    uint8_t m_bStartAnimSequence;
    uint8_t m_aAlignFlags[3];
    int32_t m_nFrameEnd;
    uint8_t m_bWrap;
    uint8_t m_aAlignWrap[3];
    int32_t m_nFramerate;
    int32_t m_nNewAnimCommandsSemaphore;
    int32_t m_nFloatLerpStartValue;
    CNetworkVar(int32_t, m_nModifyCmd);
};
static_assert(offsetof(CMaterialModifyControl, m_nModifyMode) == 0x740, "m_nModifyMode offset");
static_assert(offsetof(CMaterialModifyControl, m_nModifyCmd) == 0x760, "m_nModifyCmd offset");

CMaterialModifyControl::CMaterialModifyControl()
    : m_bStartAnimSequence(0),
      m_nFrameEnd(0),
      m_bWrap(0),
      m_nFramerate(0),
      m_nNewAnimCommandsSemaphore(0),
      m_nFloatLerpStartValue(0) {
    m_nModifyMode = -1;
    m_nFrameStart = -1;
    m_nModifyCmd = 0;
}
