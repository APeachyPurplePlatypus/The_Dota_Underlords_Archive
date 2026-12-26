// src: guess - CDebugStyleBlock::UnregisterRowInputCapture (client.dll:0xb98560, 261 B).
//      uses str "PropName", "PropValue", and CDebugStyleBlock layout from
//      0xb95080_CDebugStyleBlock_CreatePropertyRow.cpp (slot +0xf8 = UnregisterInputCapture).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

// src: RTTI (.?AVIInputCapture@panorama@@, .?AVCDefaultInputCapture@panorama@@ in client.dll)
class IInputCapture {
public:
    virtual ~IInputCapture();
};

struct DebugStyleBlockKey {
    uint16_t m_nA;
    uint16_t m_nB;
    uint32_t m_nC;
};

class CDefaultInputCapture : public IInputCapture {
public:
    CDefaultInputCapture();
    ~CDefaultInputCapture() override;
    DebugStyleBlockKey m_Key; // +0x28 in CDebugStyleBlock
};

class CInputCaptureRegistrar {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void RegisterInputCapture(IUIPanel* pPanel, IInputCapture* pCapture);   // slot 30 (+0xf0)
    virtual void UnregisterInputCapture(IUIPanel* pPanel, IInputCapture* pCapture); // slot 31 (+0xf8)
};

class CWindowInputAccess {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual CInputCaptureRegistrar* GetInputEngine(); // slot 5 (+0x28)
};

class CDebugStyleBlock : public CPanel2D, public CDefaultInputCapture {
public:
    void UnregisterRowInputCapture(CPanel2D* pPropRow); // client.dll:0xb98560 (261 B)
};

static inline CPanel2D* FindChildClient(CPanel2D* pParent, const char* pchID) {
    IUIPanel* pChild = pParent->m_pPanel->FindChild(pchID);
    if (pChild) {
        return static_cast<CPanel2D*>(pChild->ClientPtr());
    }
    return nullptr;
}

// client.dll:0xb98560 (261 B)
void CDebugStyleBlock::UnregisterRowInputCapture(CPanel2D* pPropRow) {
    reinterpret_cast<CWindowInputAccess*>(m_pPanel->GetParentWindow())->GetInputEngine()->UnregisterInputCapture(
        FindChildClient(pPropRow, "PropName")->UIPanel(), this);
    reinterpret_cast<CWindowInputAccess*>(m_pPanel->GetParentWindow())->GetInputEngine()->UnregisterInputCapture(
        FindChildClient(pPropRow, "PropValue")->UIPanel(), this);
}

} // namespace panorama
