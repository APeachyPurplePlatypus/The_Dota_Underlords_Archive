// src: schema TonemapParameters_t (eight networked floats); caller SchemaClassBindingOps<TonemapParameters_t> (0x3dde60)
#define GAME_DLL
#include "../../include/source2/tonemap_parameters.h"

// server.dll:0x3ddf20
TonemapParameters_t& TonemapParameters_t::operator=(const TonemapParameters_t& src) {
    m_flAutoExposureMin = src.m_flAutoExposureMin;
    m_flAutoExposureMax = src.m_flAutoExposureMax;
    m_flExposureCompensationScalar = src.m_flExposureCompensationScalar;
    m_flTonemapPercentTarget = src.m_flTonemapPercentTarget;
    m_flTonemapPercentBrightPixels = src.m_flTonemapPercentBrightPixels;
    m_flTonemapMinAvgLum = src.m_flTonemapMinAvgLum;
    m_flRate = src.m_flRate;
    m_flAccelerateExposureDown = src.m_flAccelerateExposureDown;
    return *this;
}
