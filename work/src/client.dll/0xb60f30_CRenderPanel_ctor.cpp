// src: RTTI .?AVCRenderPanel@panorama@@ - constructor (client.dll:0xb60f30)
#include <stdint.h>

namespace panorama {

class CRenderPanelBase {
public:
    CRenderPanelBase();
    virtual ~CRenderPanelBase();
    uint64_t m_Field8;
    uint64_t m_Field10;
    uint64_t m_Field18;
};

class CRenderPanel : public CRenderPanelBase {
public:
    CRenderPanel();
    void* m_pData;
    uint8_t m_bActive;
};

CRenderPanel::CRenderPanel()
    : CRenderPanelBase()
    , m_pData(nullptr)
    , m_bActive(0) {
}

} // namespace panorama
