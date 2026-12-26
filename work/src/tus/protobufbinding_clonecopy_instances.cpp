// src: RTTI (all 77 shipped CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::{Clone,Copy}
//            across client.dll [41] + server.dll [36]); imp:tier0.dll!g_pMemAlloc;
//      disasm server.dll:0x77bc20 (57 B Clone) & 0x776080 (51 B Copy).
// Canonical recipe: area=protobuf_gen (14.29.30037, --profile valve, /Ob3, /Iwork/include;
//      read-only tier0_memalloc.h; keeps protobuf_binding.h untouched -> 0 consumer churn).

#include "source2/tier0_memalloc.h"

class CNetMessage {
public:
    virtual ~CNetMessage() {}
};

template <int ID, class T, int G, int R, int U>
struct CNetMessagePB : public CNetMessage {
    CNetMessagePB(const CNetMessagePB& other);
    void Clear();
    void MergeFrom(const CNetMessagePB& other);
    uint64_t m_aMessagePayload[(sizeof(T) > 8 ? (sizeof(T) - 8) : 8) / 8];

    struct CProtobufBinding {
        virtual CNetMessage* Clone(const CNetMessage* pSrc) {
            return new CNetMessagePB(*static_cast<const CNetMessagePB*>(pSrc));
        }
        virtual void Copy(const CNetMessage* pSrc, CNetMessage* pDst) {
            if (pSrc != pDst) {
                CNetMessagePB* pDstMsg = static_cast<CNetMessagePB*>(pDst);
                pDstMsg->Clear();
                pDstMsg->MergeFrom(*static_cast<const CNetMessagePB*>(pSrc));
            }
        }
    };
};

class CUserMsg_ParticleManager { public: uint64_t m_aFields[25]; };
class CMsgSource1LegacyGameEvent { public: uint64_t m_aFields[5]; };
class TraceRayServerToolEvent { public: uint64_t m_aFields[5]; };
class ToolTraceRayResult { public: uint64_t m_aFields[7]; };
class ToolEvent_GetEntityInfoResult { public: uint64_t m_aFields[9]; };
class CUserMessageVoiceMask { public: uint64_t m_aFields[8]; };
class CUserMessageVGUIMenu { public: uint64_t m_aFields[5]; };
class CUserMessageShakeDir { public: uint64_t m_aFields[5]; };
class CUserMessageCameraTransition { public: uint64_t m_aFields[5]; };
class CEntityMessageRemoveAllDecals { public: uint64_t m_aFields[5]; };
class CEntityMessagePropagateForce { public: uint64_t m_aFields[5]; };
class CEntityMessageDoSpark { public: uint64_t m_aFields[8]; };
class CEntityMessageFixAngle { public: uint64_t m_aFields[6]; };
class CMsgPlaceDecalEvent { public: uint64_t m_aFields[11]; };
class CMsgTEArmorRicochet { public: uint64_t m_aFields[5]; };
class CMsgTEBeamEntPoint { public: uint64_t m_aFields[7]; };
class CMsgTEBeamPoints { public: uint64_t m_aFields[6]; };
class CMsgTEBloodStream { public: uint64_t m_aFields[6]; };
class CMsgTEBSPDecal { public: uint64_t m_aFields[7]; };
class CMsgTEBubbles { public: uint64_t m_aFields[7]; };
class CMsgTEBubbleTrail { public: uint64_t m_aFields[7]; };
class CMsgTEDecal { public: uint64_t m_aFields[7]; };
class CMsgTEEnergySplash { public: uint64_t m_aFields[6]; };
class CMsgTEExplosion { public: uint64_t m_aFields[10]; };
class CMsgTEDust { public: uint64_t m_aFields[6]; };
class CMsgTEShatterSurface { public: uint64_t m_aFields[10]; };
class CMsgTEImpact { public: uint64_t m_aFields[6]; };
class CMsgTEMuzzleFlash { public: uint64_t m_aFields[6]; };
class CMsgTEPhysicsProp { public: uint64_t m_aFields[10]; };
class CMsgTEProjectedDecal { public: uint64_t m_aFields[6]; };
class CMsgTESparks { public: uint64_t m_aFields[6]; };
class CMsgTEWorldDecal { public: uint64_t m_aFields[6]; };

// src: RTTI (client.dll:0x723d30, client.dll:0x723d70, server.dll:0x780790, server.dll:0x7807d0)
template CNetMessage* CNetMessagePB<145, CUserMsg_ParticleManager, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<145, CUserMsg_ParticleManager, 13, 1, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x72e720, server.dll:0x776080)
template void CNetMessagePB<207, CMsgSource1LegacyGameEvent, 5, 1, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x789430, server.dll:0x77bc20)
template CNetMessage* CNetMessagePB<-1, TraceRayServerToolEvent, 11, 1, 0>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x789880, server.dll:0x77c070)
template CNetMessage* CNetMessagePB<-1, ToolTraceRayResult, 11, 1, 0>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x78ac80, client.dll:0x78acc0, server.dll:0x77d470, server.dll:0x77d4b0)
template CNetMessage* CNetMessagePB<-1, ToolEvent_GetEntityInfoResult, 11, 1, 0>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<-1, ToolEvent_GetEntityInfoResult, 11, 1, 0>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x78d470)
template CNetMessage* CNetMessagePB<128, CUserMessageVoiceMask, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x78ec40, server.dll:0x79cec0)
template void CNetMessagePB<127, CUserMessageVGUIMenu, 13, 1, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x790650, server.dll:0x79e8d0)
template CNetMessage* CNetMessagePB<121, CUserMessageShakeDir, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x7941c0)
template CNetMessage* CNetMessagePB<143, CUserMessageCameraTransition, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x796cc0)
template CNetMessage* CNetMessagePB<138, CEntityMessageRemoveAllDecals, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x7971b0, server.dll:0x7a5690)
template CNetMessage* CNetMessagePB<139, CEntityMessagePropagateForce, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x7976c0, server.dll:0x7a5ba0)
template CNetMessage* CNetMessagePB<140, CEntityMessageDoSpark, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x797bd0, server.dll:0x7a60b0)
template CNetMessage* CNetMessagePB<141, CEntityMessageFixAngle, 13, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x852660, client.dll:0x8526a0)
template CNetMessage* CNetMessagePB<201, CMsgPlaceDecalEvent, 12, 1, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<201, CMsgPlaceDecalEvent, 12, 1, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x8ca920, server.dll:0xa60310)
template CNetMessage* CNetMessagePB<401, CMsgTEArmorRicochet, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8cad50, client.dll:0x8cad90, server.dll:0xa60740, server.dll:0xa60780)
template CNetMessage* CNetMessagePB<402, CMsgTEBeamEntPoint, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<402, CMsgTEBeamEntPoint, 5, 0, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x8cb7d0, client.dll:0x8cb810, server.dll:0xa611c0, server.dll:0xa61200)
template CNetMessage* CNetMessagePB<404, CMsgTEBeamPoints, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<404, CMsgTEBeamPoints, 5, 0, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x8cc1a0, server.dll:0xa61b90)
template CNetMessage* CNetMessagePB<418, CMsgTEBloodStream, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8cc5e0, client.dll:0x8cc620, server.dll:0xa61fd0, server.dll:0xa62010)
template CNetMessage* CNetMessagePB<407, CMsgTEBSPDecal, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<407, CMsgTEBSPDecal, 5, 0, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x8cca80, server.dll:0xa62470)
template CNetMessage* CNetMessagePB<408, CMsgTEBubbles, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8cceb0, server.dll:0xa628a0)
template CNetMessage* CNetMessagePB<409, CMsgTEBubbleTrail, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8cd2e0, server.dll:0xa62cd0)
template CNetMessage* CNetMessagePB<410, CMsgTEDecal, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8d39a0, server.dll:0xa63700)
template CNetMessage* CNetMessagePB<412, CMsgTEEnergySplash, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8d3de0, client.dll:0x8d3e20, server.dll:0x98df60, server.dll:0x98dfa0)
template CNetMessage* CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x8d4660, server.dll:0xa63fa0)
template CNetMessage* CNetMessagePB<420, CMsgTEDust, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8d4aa0, client.dll:0x8d4ae0, server.dll:0xa643e0, server.dll:0xa64420)
template CNetMessage* CNetMessagePB<414, CMsgTEShatterSurface, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<414, CMsgTEShatterSurface, 5, 0, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x8d55e0, server.dll:0xa678c0)
template CNetMessage* CNetMessagePB<416, CMsgTEImpact, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8d5fd0, server.dll:0xa682b0)
template CNetMessage* CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8d6410, client.dll:0x8d6450, server.dll:0xa686f0, server.dll:0xa68730)
template CNetMessage* CNetMessagePB<423, CMsgTEPhysicsProp, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
template void CNetMessagePB<423, CMsgTEPhysicsProp, 5, 0, 1>::CProtobufBinding::Copy(const CNetMessage*, CNetMessage*);
// src: RTTI (client.dll:0x8d6e60, server.dll:0xa69140)
template CNetMessage* CNetMessagePB<425, CMsgTEProjectedDecal, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8d77c0, server.dll:0xa69aa0)
template CNetMessage* CNetMessagePB<422, CMsgTESparks, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
// src: RTTI (client.dll:0x8d7c00, server.dll:0xa69ee0)
template CNetMessage* CNetMessagePB<411, CMsgTEWorldDecal, 5, 0, 1>::CProtobufBinding::Clone(const CNetMessage*);
