#pragma once
// src: RTTI (.?AVCTraceFilterPushFinal@@ in server.dll, COL off=0x0);
//      reads trace_filter_skip_two.h & server_entities.h read-only.
// Standalone Source 2 server CTraceFilterPushFinal header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"
#include "trace_filter_skip_two.h"

namespace TraceFilterPushFinalDetail {

class IPhysicsBodyObject {
public:
    virtual void Pb000(); virtual void Pb001(); virtual void Pb002(); virtual void Pb003();
    virtual void Pb004(); virtual void Pb005(); virtual void Pb006(); virtual void Pb007();
    virtual void Pb008(); virtual void Pb009(); virtual void Pb010(); virtual void Pb011();
    virtual void Pb012(); virtual void Pb013(); virtual void Pb014(); virtual void Pb015();
    virtual void Pb016(); virtual void Pb017(); virtual void Pb018(); virtual void Pb019();
    virtual void Pb020(); virtual void Pb021(); virtual void Pb022(); virtual void Pb023();
    virtual void Pb024(); virtual void Pb025(); virtual void Pb026(); virtual void Pb027();
    virtual void Pb028(); virtual void Pb029(); virtual void Pb030(); virtual void Pb031();
    virtual void Pb032(); virtual void Pb033(); virtual void Pb034(); virtual void Pb035();
    virtual void Pb036(); virtual void Pb037(); virtual void Pb038(); virtual void Pb039();
    virtual void Pb040(); virtual void Pb041(); virtual void Pb042(); virtual void Pb043();
    virtual void Pb044(); virtual void Pb045(); virtual void Pb046(); virtual void Pb047();
    virtual void Pb048(); virtual void Pb049(); virtual void Pb050(); virtual void Pb051();
    virtual void Pb052(); virtual void Pb053(); virtual void Pb054(); virtual void Pb055();
    virtual void Pb056(); virtual void Pb057(); virtual void Pb058(); virtual void Pb059();
    virtual void Pb060(); virtual void Pb061(); virtual void Pb062(); virtual void Pb063();
    virtual void Pb064(); virtual void Pb065(); virtual void Pb066(); virtual void Pb067();
    virtual void Pb068(); virtual void Pb069(); virtual void Pb070(); virtual void Pb071();
    virtual void Pb072(); virtual void Pb073(); virtual void Pb074(); virtual void Pb075();
    virtual void Pb076(); virtual void Pb077(); virtual void Pb078(); virtual void Pb079();
    virtual void Pb080(); virtual void Pb081(); virtual void Pb082(); virtual void Pb083();
    virtual void Pb084(); virtual void Pb085(); virtual void Pb086(); virtual void Pb087();
    virtual void Pb088(); virtual void Pb089(); virtual void Pb090(); virtual void Pb091();
    virtual void Pb092(); virtual void Pb093(); virtual void Pb094(); virtual void Pb095();
    virtual void Pb096(); virtual void Pb097(); virtual void Pb098(); virtual void Pb099();
    virtual void Pb100(); virtual void Pb101(); virtual void Pb102(); virtual void Pb103();
    virtual void Pb104(); virtual void Pb105(); virtual void Pb106(); virtual void Pb107();
    virtual void Pb108(); virtual void Pb109(); virtual void Pb110(); virtual void Pb111();
    virtual void Pb112(); virtual void Pb113(); virtual void Pb114(); virtual void Pb115();
    virtual void Pb116(); virtual void Pb117(); virtual void Pb118(); virtual void Pb119();
    virtual void Pb120(); virtual void Pb121(); virtual void Pb122(); virtual void Pb123();
    virtual void Pb124(); virtual void Pb125(); virtual void Pb126(); virtual void Pb127();
    virtual void Pb128(); virtual void Pb129(); virtual void Pb130(); virtual void Pb131();
    virtual void Pb132(); virtual void Pb133(); virtual void Pb134(); virtual void Pb135();
    virtual void Pb136(); virtual void Pb137(); virtual void Pb138(); virtual void Pb139();
    virtual void Pb140(); virtual void Pb141(); virtual void Pb142(); virtual void Pb143();
    virtual void Pb144(); virtual void Pb145(); virtual void Pb146(); virtual void Pb147();
    virtual void Pb148(); virtual void Pb149(); virtual void Pb150(); virtual void Pb151();
    virtual void Pb152(); virtual void Pb153(); virtual void Pb154(); virtual void Pb155();
    virtual void Pb156(); virtual void Pb157(); virtual void Pb158(); virtual void Pb159();
    virtual void Pb160(); virtual void Pb161(); virtual void Pb162(); virtual void Pb163();
    virtual void Pb164();
    virtual bool IsAsleep(); // slot 165 (+0x528)
};

class IPhysicsObjectList {
public:
    virtual void Pl00(); virtual void Pl01(); virtual void Pl02(); virtual void Pl03();
    virtual void Pl04(); virtual void Pl05(); virtual void Pl06(); virtual void Pl07();
    virtual void Pl08(); virtual void Pl09(); virtual void Pl10(); virtual void Pl11();
    virtual int32_t GetCount();                    // slot 12 (+0x60)
    virtual void Pl13();
    virtual IPhysicsBodyObject* GetObject(int32_t nIdx); // slot 14 (+0x70)
};

struct CPhysicsSkeletonState : public CGameSceneNode {
    uint64_t m_nNodeOwner160;           // +0x160
    uint64_t m_nNodeFlags168;           // +0x168
    CUtlVectorRaw m_vecModelBindings;   // +0x170..+0x188
    CUtlVectorRaw m_vecBoneTransforms;  // +0x188..+0x1a0
    CUtlVectorRaw m_vecHitboxSets;      // +0x1a0..+0x1b8
    CUtlVectorRaw m_vecAttachments;     // +0x1b8..+0x1d0
    CUtlVectorRaw m_vecClothSimulators; // +0x1d0..+0x1e8
    CUtlVectorRaw m_vecPhysicsBodies;   // +0x1e8..+0x200
    CUtlVectorRaw m_vecPhysicsJoints;   // +0x200..+0x218
    CUtlVectorRaw m_vecCollisionShapes; // +0x218..+0x230
    uint64_t m_nModelResourceHandle;    // +0x230
    uint64_t m_nMaterialGroupHash;      // +0x238
    uint64_t m_nMeshGroupMask;          // +0x240
    uint64_t m_nSkeletonFlags;          // +0x248
    IPhysicsObjectList* m_pPhysObjects; // +0x250
};
static_assert(offsetof(CPhysicsSkeletonState, m_pPhysObjects) == 0x250, "m_pPhysObjects");

class IBodySceneNode {
public:
    virtual void Bn00(); virtual void Bn01(); virtual void Bn02(); virtual void Bn03();
    virtual void Bn04(); virtual void Bn05(); virtual void Bn06(); virtual void Bn07();
    virtual void Bn08();
    virtual CPhysicsSkeletonState* GetSkeletonInstance(); // slot 9 (+0x48)
};

struct CBodyComponentPhysicsView {
    virtual ~CBodyComponentPhysicsView();
    IBodySceneNode* m_pSceneNode; // +0x08
};

struct CPushEntityView {
    CBodyComponentPhysicsView* GetBodyComponent(const CBaseEntity* pEnt) {
        CBodyComponentPhysicsView* pOut = nullptr;
        memcpy(&pOut, &pEnt->m_CBodyComponent, sizeof(pOut));
        return pOut;
    }
};

inline IPhysicsBodyObject* GetPrimaryPhysicsObject(const CBaseEntity* pEnt) {
    CPushEntityView view;
    CBodyComponentPhysicsView* pBody = view.GetBodyComponent(pEnt);
    if (!pBody) {
        return nullptr;
    }
    CPhysicsSkeletonState* pSkel = pBody->m_pSceneNode->GetSkeletonInstance();
    if (!pSkel) {
        return nullptr;
    }
    IPhysicsObjectList* pList = pSkel->m_pPhysObjects;
    if (!pList || pList->GetCount() <= 0) {
        return nullptr;
    }
    return pList->GetObject(0);
}

bool BaseTraceFilterShouldHitEntity(CTraceFilterSimple* pSelf, CBaseEntity* pEntity); // src: server.dll:0x74fd10

} // namespace TraceFilterPushFinalDetail

// ---- CTraceFilterPushFinal (base CTraceFilterSimple 0x40) ----
class CTraceFilterPushFinal : public CTraceFilterSimple {
public:
    bool ShouldHitEntity(void* pEntity) override; // server.dll:0x8b3630 (231 B)
};
static_assert(sizeof(CTraceFilterPushFinal) == 0x40, "CTraceFilterPushFinal size");
