// src: RTTI (.?AVCOrnamentProp@@ in server.dll);
//      datamap (server.dll:0x07ec30 COrnamentProp_DataDesc binds InputSetAttached -> 0x922af0);
//      schema (work/schemas/server.dll.json: COrnamentProp 0xb00, base CDynamicProp 0xaf8).
// Reconstructed Source 2 server COrnamentProp::InputSetAttached (server.dll:0x922af0, 266 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_devtest.h"
#include "source2/entity_io.h"
#include "source2/server_entity_name_search.h"

static int32_t s_nOrnamentUpdateTransmitDepth; // src: server.dll:0x1298bdc

// src: RTTI (.?AVCOrnamentProp@@); schema (COrnamentProp 0xb00, base CDynamicProp 0xaf8)
class COrnamentProp : public CDynamicProp {
public:
    virtual void UpdateNavObstacle(); // slot 268 (+0x860)

    void InputSetAttached(inputdata_t& inputdata); // src: server.dll:0x922af0 (266 B)

    CUtlSymbolLarge m_initialOwner; // +0xaf8
};
static_assert(offsetof(COrnamentProp, m_initialOwner) == 0xaf8, "COrnamentProp::m_initialOwner");
static_assert(sizeof(COrnamentProp) == 0xb00, "COrnamentProp size");

// server.dll:0x922af0 (266 B)
void COrnamentProp::InputSetAttached(inputdata_t& inputdata) {
    CBaseEntity* pOwner = FindEntityByName(nullptr, InputValueString(inputdata.value), this,
                                           static_cast<CBaseEntity*>(inputdata.pActivator),
                                           static_cast<CBaseEntity*>(inputdata.pCaller));
    if (pOwner) {
        SetEffects(static_cast<int>(m_fEffects & ~0x20u));
        m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60u;
        if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
            ++s_nOrnamentUpdateTransmitDepth;
            UpdateTransmitState();
            --s_nOrnamentUpdateTransmitDepth;
        }
        FollowEntity(pOwner, true);
    }
}
