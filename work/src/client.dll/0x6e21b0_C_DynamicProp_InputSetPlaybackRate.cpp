// src: str "InputSetPlaybackRate" (client.dll:0x6e2360 C_DynamicProp data desc @ 0x6e3252)
// client.dll:0x6e21b0 (194 B)
#include "source2/client_props.h"
#include "source2/entity_io.h"

class CBaseAnimGraphController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void SetPlaybackRate(float flRate); // slot 22 (+0xb0)
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual float GetPlaybackRate() const;      // slot 29 (+0xe8)
};

class CPropSkeletonView {
public:
    uint8_t m_SkeletonPrefix[0x3c0];             // RULE-EXCEPTION: filler-member, local single-function view of skeleton instance
    CBaseAnimGraphController* m_pAnimController; // +0x3c0
};

class CPropSceneNodeView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual CPropSkeletonView* GetSkeletonInstanceConst() const; // slot 8 (+0x40)
    virtual CPropSkeletonView* GetSkeletonInstance();            // slot 9 (+0x48)
};

class C_DynamicPropPlayback : public C_DynamicProp {
public:
    void InputSetPlaybackRate(inputdata_t& inputdata);
};

void C_DynamicPropPlayback::InputSetPlaybackRate(inputdata_t& inputdata) {
    CPropSceneNodeView* pNode = reinterpret_cast<CPropSceneNodeView*>(m_pGameSceneNode);
    CPropSkeletonView* pReadSkel = pNode->GetSkeletonInstanceConst();
    CBaseAnimGraphController* pReadCtrl = pReadSkel ? pReadSkel->m_pAnimController : nullptr;
    float flOldRate = pReadCtrl->GetPlaybackRate();
    float flNewRate = InputValueFloat(inputdata.value);
    CPropSceneNodeView* pWriteNode = reinterpret_cast<CPropSceneNodeView*>(m_pGameSceneNode);
    CPropSkeletonView* pWriteSkel = pWriteNode->GetSkeletonInstance();
    CBaseAnimGraphController* pWriteCtrl = pWriteSkel ? pWriteSkel->m_pAnimController : nullptr;
    pWriteCtrl->SetPlaybackRate(flNewRate);
    if ((flOldRate < 0.0f && flNewRate >= 0.0f) || (flOldRate > 0.0f && flNewRate <= 0.0f)) {
        m_bFiredStartEndOutput = false;
    }
}
