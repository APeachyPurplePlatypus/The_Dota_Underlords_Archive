// src: disasm server.dll:0xb0f880 and 0xb105f0 / client.dll:0xa44050 and 0xa44dc0: the sample cache of the public SDK
//      CCurveData (choreoevent.h) is a separately allocated vector in Source 2

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/choreo_scene.h"

void CCurveData::RemoveAllSamples() {
    m_Ramp.RemoveAll();
    delete m_pRampCache;
    m_pRampCache = nullptr;
}

void CCurveData::Clear() {
    delete m_pRampCache;
    m_pRampCache = nullptr;
}
