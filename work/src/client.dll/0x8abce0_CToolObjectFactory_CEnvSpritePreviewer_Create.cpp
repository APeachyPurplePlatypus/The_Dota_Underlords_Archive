// src: RTTI CEnvSpritePreviewer (vftable client.dll:0xe9cd68) and CToolObjectFactory<CEnvSpritePreviewer>
//      (vftable client.dll:0xe9cd58 slot 0 -> 0x8abce0); fields verified against destructor 0x89ea20
//      (releases m_hMaterial at +0x10), 0x89ead0, and 0x89efc0 (reads m_nWidth/+0x18, m_nHeight/+0x1c,
//      m_Color/+0x24). Matched via local MSVC permuter / near-miss registry.
// Area game: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tool_object_factory.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier1/kv3.h"

class CEnvSpritePreviewer : public IToolObject {
public:
    explicit CEnvSpritePreviewer(void* pEntity)
        : IToolObject(pEntity), m_hMaterial{nullptr}, m_nWidth(0), m_nHeight(0),
          m_bInitialized(false), m_Color(1.f, 1.f, 1.f, 1.f), m_flScale(1.f) {}
    ~CEnvSpritePreviewer() override;

private:
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial;
    int m_nWidth;
    int m_nHeight;
    bool m_bInitialized;
    Vector4D m_Color;
    float m_flScale;
};
static_assert(sizeof(CEnvSpritePreviewer) == 0x38, "sprite preview allocation");

// src: RTTI CToolObjectFactory<CEnvSpritePreviewer>
// client.dll:0x8abce0 (113 B)
template class CToolObjectFactory<CEnvSpritePreviewer>;
