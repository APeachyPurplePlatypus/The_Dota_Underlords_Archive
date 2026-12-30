#pragma once
// src: RTTI (.?AVC_RopeKeyframe@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_RopeKeyframe, sizeof 2768, 41 fields)
// Canonical Source 2 C_RopeKeyframe header (reads client_entities.h, client_dac_worldparticles.h, client_dac_input.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;
#include "client_dac_worldparticles.h"
#include "client_dac_input.h"
#include "tier1/bitvec.h"
#include "tier1/utllinkedlist.h"

class C_RopeKeyframe;
class CEntityMessagePropagateForce; // usermessages.proto

// src: Source SDK 2013 game/shared/simple_physics.h
class CSimplePhysics {
public:
    class CNode {
    public:
        Vector m_vPos;       // +0x00
        Vector m_vPrevPos;   // +0x0c
        Vector m_vPredicted; // +0x18
    };

    double m_flPredictedTime; // +0x00
    int m_iCurTick;           // +0x08
    float m_flTimeStep;       // +0x0c
    float m_flTimeStepMul;    // +0x10
};
static_assert(sizeof(CSimplePhysics::CNode) == 0x24, "CSimplePhysics::CNode size");
static_assert(sizeof(CSimplePhysics) == 0x18, "CSimplePhysics size");

// src: Source SDK 2013 game/client/rope_physics.h; offsets from C_RopeKeyframe's constructor (client.dll:0x800f57..),
//      FinishInit (client.dll:0x801e5c..0x801ee2) and the simulate call (client.dll:0x80248d).
class CBaseRopePhysics {
public:
    struct CRopeSpring {
        CSimplePhysics::CNode* m_pNode1; // +0x00
        CSimplePhysics::CNode* m_pNode2; // +0x08
    };

    virtual void GetNodeForces(CSimplePhysics::CNode* pNodes, int iNode, Vector* pAccel);
    virtual void ApplyConstraints(CSimplePhysics::CNode* pNodes, int nNodes);

    int NumNodes() const { return m_nNodes; }
    CSimplePhysics::CNode* GetNode(int iNode) { return &m_pNodes[iNode]; }

    void* m_pDelegate;              // +0x08 (CSimplePhysics::IHelper*)
    CSimplePhysics::CNode* m_pNodes; // +0x10
    int m_nNodes;                   // +0x18
    CRopeSpring* m_pSprings;        // +0x20
    float m_flTotalLength;          // +0x28
    float m_flNodeDist;             // +0x2c
    float* m_flNodeDistances;       // +0x30 guess: name (per-spring lengths)
    CSimplePhysics m_Physics;       // +0x38
};
static_assert(offsetof(CBaseRopePhysics, m_pNodes) == 0x10, "CBaseRopePhysics::m_pNodes");
static_assert(sizeof(CBaseRopePhysics) == 0x50, "CBaseRopePhysics size");

template <int NUM_NODES>
class CRopePhysics : public CBaseRopePhysics {
public:
    CSimplePhysics::CNode m_Nodes[NUM_NODES];
    CRopeSpring m_Springs[NUM_NODES - 1];
    float m_NodeDistances[NUM_NODES - 1]; // guess: name
};
static_assert(sizeof(CRopePhysics<10>) == 0x270, "CRopePhysics<10> size");

struct CRopeThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

template <int NTag>
struct CRopeStrongHandle {
    CDacWpResourceBinding* m_pBinding; // +0x00

    // forceinline: Valve CStrongHandle::~CStrongHandle FORCEINLINE inlined twice into client.dll:0x8010d0
    __forceinline ~CRopeStrongHandle() {
        if (m_pBinding && g_pDacWpResourceSystem) {
            if ((m_pBinding->m_nFlags & 0x20u) != 0) {
                g_pDacWpResourceSystem->TrackRelease(m_pBinding, 2, &m_pBinding);
            }
            // volatile: lock dec refcount at client.dll:0x801117 / 0x80117b
            _InterlockedDecrement(static_cast<volatile long*>(static_cast<void*>(&m_pBinding->m_nRefCount)));
            if (IDacWpResourceSystem* pRes = g_pDacWpResourceSystem) {
                // volatile: atomic refcount load at client.dll:0x80112a / 0x80118c
                int32_t nRef = *static_cast<const volatile int32_t*>(static_cast<const void*>(&m_pBinding->m_nRefCount));
                if (nRef == 0) {
                    pRes->ReleaseResource(m_pBinding);
                }
            }
            m_pBinding = nullptr;
        }
    }
};
static_assert(sizeof(CRopeStrongHandle<0>) == 0x08, "CRopeStrongHandle size");

extern CUtlLinkedList<C_RopeKeyframe*, int> g_Ropes; // src: client.dll:0x10b9958 public SDK name
extern CRopeThinkList g_RopeThinkList;             // src: client.dll:0x10bda30

extern void Rope_BaseModelOnDataChanged(C_BaseEntity* pEnt, int32_t nType);   // src: client.dll:0x7ca2b0
extern void Rope_ClientThinkThunk();                                          // src: client.dll:0x08fbfc

class C_RopeKeyframe : public C_BaseModelEntity {
public:
    // src: RTTI .?AVCPhysicsDelegate@C_RopeKeyframe@@ (vtable client.dll 0xd99358, 3 slots: 0x8000f0, 0x800a10 and the
    //      binding getter 0x307ba0); schema C_RopeKeyframe::CPhysicsDelegate (0x10, m_pKeyframe +8); public SDK
    //      c_rope.h (`class CPhysicsDelegate : public CSimplePhysics::IHelper`: GetNodeForces, ApplyConstraints).
    class CPhysicsDelegate {
    public:
        virtual void GetNodeForces(CSimplePhysics::CNode* pNodes, int iNode, Vector* pAccel); // slot 0: client.dll:0x8000f0
        virtual void ApplyConstraints(CSimplePhysics::CNode* pNodes, int nNodes);             // slot 1: client.dll:0x800a10
        virtual CSchemaClassBinding* Schema_DynamicBinding();                                 // slot 2
        static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);                // op 0 of the schema class ops (guess name)

        C_RopeKeyframe* m_pKeyframe; // +0x08
    };

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CBitVec<10> m_LinksTouchingSomething;               // +0x06e8 (1768)
    int32_t m_nLinksTouchingSomething;                  // +0x06ec (1772)
    bool m_bApplyWind;                                  // +0x06f0 (1776)
    uint8_t m_nAlign6F1[3];                             // +0x06f1..+0x06f4
    int32_t m_fPrevLockedPoints;                        // +0x06f4 (1780)
    int32_t m_iForcePointMoveCounter;                   // +0x06f8 (1784)
    bool m_bPrevEndPointPos[2];                         // +0x06fc (1788)
    uint8_t m_nAlign6FE[2];                             // +0x06fe..+0x0700
    Vector m_vPrevEndPointPos[2];                       // +0x0700 (1792)
    float m_flCurScroll;                                // +0x0718 (1816)
    float m_flScrollSpeed;                              // +0x071c (1820)
    uint16_t m_RopeFlags;                               // +0x0720 (1824)
    uint8_t m_nAlign722[6];                             // +0x0722..+0x0728
    CRopeStrongHandle<0> m_iRopeMaterialModelIndex;     // +0x0728 (1832)
    CRopePhysics<10> m_RopePhysics;                     // +0x0730..+0x09a0 (Source SDK name)
    Vector m_LightValues[10];                           // +0x09a0..+0x0a18 (2464)
    uint8_t m_nSegments;                                // +0x0a18 (2584)
    uint8_t m_nAlignA19[3];                             // +0x0a19..+0x0a1c
    CBaseHandle m_hStartPoint;                          // +0x0a1c (2588)
    CBaseHandle m_hEndPoint;                            // +0x0a20 (2592)
    uint16_t m_iStartAttachment;                        // +0x0a24 (2596)
    uint16_t m_iEndAttachment;                          // +0x0a26 (2598)
    uint8_t m_Subdiv;                                   // +0x0a28 (2600)
    uint8_t m_nAlignA29;                                // +0x0a29
    int16_t m_RopeLength;                               // +0x0a2a (2602)
    int16_t m_Slack;                                    // +0x0a2c (2604)
    uint8_t m_nAlignA2E[2];                             // +0x0a2e..+0x0a30
    float m_TextureScale;                               // +0x0a30 (2608)
    uint8_t m_fLockedPoints;                            // +0x0a34 (2612)
    uint8_t m_nChangeCount;                             // +0x0a35 (2613)
    uint8_t m_nAlignA36[2];                             // +0x0a36..+0x0a38
    float m_Width;                                      // +0x0a38 (2616)
    uint32_t m_nAlignA3C;                               // +0x0a3c
    CPhysicsDelegate m_PhysicsDelegate;                 // +0x0a40..+0x0a50 (2624)
    CRopeStrongHandle<1> m_hMaterial;                   // +0x0a50 (2640)
    int32_t m_TextureHeight;                            // +0x0a58 (2648)
    Vector m_vecImpulse;                                // +0x0a5c (2652)
    Vector m_vecPreviousImpulse;                        // +0x0a68 (2664)
    float m_flCurrentGustTimer;                         // +0x0a74 (2676)
    float m_flCurrentGustLifetime;                      // +0x0a78 (2680)
    float m_flTimeToNextGust;                           // +0x0a7c (2684)
    Vector m_vWindDir;                                  // +0x0a80 (2688)
    Vector m_vColorMod;                                 // +0x0a8c (2700)
    Vector m_vCachedEndPointAttachmentPos[2];           // +0x0a98 (2712)
    QAngle m_vCachedEndPointAttachmentAngle[2];         // +0x0ab0 (2736)
    bool m_bConstrainBetweenEndpoints;                  // +0x0ac8 (2760)
    uint8_t m_bEndPointAttachmentPositionsDirty : 1;    // +0x0ac9 bit 0
    uint8_t m_bEndPointAttachmentAnglesDirty : 1;       // +0x0ac9 bit 1
    uint8_t m_bNewDataThisFrame : 1;                    // +0x0ac9 bit 2
    uint8_t m_bPhysicsInitted : 1;                      // +0x0ac9 bit 3
    uint8_t m_nAlignACA[6];                             // +0x0aca..+0x0ad0

    void UpdateOnRemove() override;                          // slot 10: client.dll:0x801330
    bool OnPropagateForce(const CEntityMessagePropagateForce& msg); // src: client.dll:0x803ca0 guess: name

    void FinishInit(); // src: client.dll:0x801ca0
    bool GetAttachment(uint8_t nAttachment, void* pMatrix) override; // slot 66: client.dll:0x802a10

    C_RopeKeyframe();
    void PostInit();                    // src: client.dll:0x8011e0
    void OnDataChanged(int32_t nType);  // src: client.dll:0x801b90
};
static_assert(offsetof(C_RopeKeyframe, m_LinksTouchingSomething) == 0x6e8, "C_RopeKeyframe::m_LinksTouchingSomething");
static_assert(offsetof(C_RopeKeyframe, m_iRopeMaterialModelIndex) == 0x728, "C_RopeKeyframe::m_iRopeMaterialModelIndex");
static_assert(offsetof(C_RopeKeyframe, m_LightValues) == 0x9a0, "C_RopeKeyframe::m_LightValues");
static_assert(offsetof(C_RopeKeyframe, m_hMaterial) == 0xa50, "C_RopeKeyframe::m_hMaterial");
static_assert(offsetof(C_RopeKeyframe, m_bConstrainBetweenEndpoints) == 0xac8, "C_RopeKeyframe::m_bConstrainBetweenEndpoints");
static_assert(sizeof(C_RopeKeyframe) == 2768, "C_RopeKeyframe size");
