// src: server.dll:0x9bcbb0..0x9bcd81 (7ch, 465 B) / client.dll:0x915290..0x915461 (7ch, 465 B)
//      CEconItemVisuals::DestroySubA (reset/clear helper called from ~CEconItemVisuals and BInitFromKV).
//      Co-located with CEconItemSchema::~CEconItemSchema (server.dll:0x2981c0, client.dll:0x666330, same
//      econ_item_schema.cpp TU): sharing the CUtlRBTree destructor keeps ~CUtlRBTree out-of-line under /Ob3,
//      matching the shipped call to server.dll:0x2817e0 / client.dll:0x123b40.

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def.h"
#include "source2/econ_item_system.h"
#include "source2/econ_schema_map_elements.h"
#include "source2/econ_item_attribute.h"
#include "source2/econ_loot_list_definition.h"

void CEconItemVisuals::DestroySubA()
{
    if (m_pStyles) {
        for (int i = 0; i < m_pStyles->Count(); ++i) {
            ItemSystem()->GetItemSchema()->DeleteStyleInfo((*m_pStyles)[i]);
        }
        m_pStyles->Purge();
        delete m_pStyles;
    }

    m_AssetModifiers.Purge();

    if (m_pAnimationModifiers) {
        delete m_pAnimationModifiers;
        m_pAnimationModifiers = nullptr;
    }

    if (m_pCustomVisualsMap) {
        delete m_pCustomVisualsMap;
        m_pCustomVisualsMap = nullptr;
    }

    if (m_pPlayerCardInfo) {
        delete m_pPlayerCardInfo;
        m_pPlayerCardInfo = nullptr;
    }
}

// src: server.dll:0x2981c0, client.dll:0x666330 (real shipped destructor from econ_item_schema.cpp)
CEconItemSchema::~CEconItemSchema()
{
    Reset();
}
