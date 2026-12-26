#pragma once
// src: RTTI (.?AVC_EntityDissolve@@, .?AVIMotionEvent@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_EntityDissolve, sizeof 1840, 13 fields)
// Canonical Source 2 C_EntityDissolve header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class IDissolvePhysicsObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66();
    virtual void GetAngularVelocity(Vector* pOut); // slot 67 (+0x218)
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
    virtual void v184(); virtual void v185();
    virtual const Vector& GetVelocity(Vector* pOut); // slot 186 (+0x5d0)
};

class IDissolveBoundsEntity : public C_BaseEntity {
public:
    virtual void v251();
};

class IDissolveParentEntity {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
    virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187();
    virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
    virtual void v192(); virtual void v193(); virtual void v194();
    virtual void GetRenderBounds(Vector& theMins, Vector& theMaxs); // slot 195 (+0x618)
};

class IDissolvePhysicsEnv {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void DestroyMotionController(void* pController); // slot 10 (+0x50)
};

struct CDissolvePhysicsWorldEntry {
    void* m_pReserved00;           // +0x00
    IDissolvePhysicsEnv* m_pEnv;   // +0x08
};

struct CDissolvePhysicsWorldMgr {
    CDissolvePhysicsWorldEntry* GetWorld(uint32_t nWorldGroupId, uint32_t nSubId); // src: client.dll:0x2b8450
};

class IDissolveGlowManager {
public:
    virtual void v00(); virtual void v01();
    virtual void UnregisterGlow(CEntityHandle hEnt); // slot 2 (+0x10)
};

struct CDissolveGravityConVar {
    uint8_t m_Opaque00[0x54]; // +0x00..+0x54 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before float value (+0x54)
    float m_flValue;          // +0x54
};
static_assert(offsetof(CDissolveGravityConVar, m_flValue) == 0x54, "CDissolveGravityConVar::m_flValue");

struct CDissolveThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

class IMotionEvent {
public:
    virtual int32_t Simulate(void* pController, IDissolvePhysicsObject* pObject, float flDeltaTime, Vector& linear, Vector& angular) = 0;
};
static_assert(sizeof(IMotionEvent) == 0x08, "IMotionEvent size");

extern CDissolvePhysicsWorldMgr* g_pDissolvePhysicsWorldMgr; // src: client.dll:0x1131fc8
extern IDissolveGlowManager* g_pDissolveGlowManager;         // src: client.dll:0x10ab850
extern CDissolveGravityConVar* g_pDissolveGravityConVar;     // src: client.dll:0x1173678
extern CDissolveThinkList g_DissolveThinkList;               // src: client.dll:0x10bda30

extern void Dissolve_BaseModelOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0
extern void Dissolve_BaseEntityUpdateOnRemove(C_BaseEntity* pEnt);                    // src: client.dll:0x7c56c0
extern float Dissolve_VectorNormalize(Vector& v);                                     // src: client.dll:0xadd1d0
extern void Dissolve_ClientThinkThunk();                                              // src: client.dll:0x08fbfc

class C_EntityDissolve : public C_BaseModelEntity, public IMotionEvent {
public:
    float m_flStartTime;           // +0x06f0 (1776)
    float m_flFadeInStart;         // +0x06f4 (1780)
    float m_flFadeInLength;        // +0x06f8 (1784)
    float m_flFadeOutModelStart;   // +0x06fc (1788)
    float m_flFadeOutModelLength;  // +0x0700 (1792)
    float m_flFadeOutStart;        // +0x0704 (1796)
    float m_flFadeOutLength;       // +0x0708 (1800)
    float m_flNextSparkTime;       // +0x070c (1804)
    int32_t m_nDissolveType;       // +0x0710 (1808)
    Vector m_vDissolverOrigin;     // +0x0714 (1812)
    int32_t m_nMagnitude;          // +0x0720 (1824)
    bool m_bCoreExplode;           // +0x0724 (1828)
    bool m_bLinkedToServerEnt;     // +0x0725 (1829)
    uint8_t m_nAlign726[2];        // +0x0726..+0x0728
    void* m_pMotionController;     // +0x0728 (inside m_bLinkedToServerEnt schema span 11 B)

    void GetRenderBounds(Vector& theMins, Vector& theMaxs) override;  // slot 195: client.dll:0x7f1d90 (public SDK c_entitydissolve.cpp)
    void OnDataChanged(int32_t nUpdateType);                          // src: client.dll:0x7f1e20
    void UpdateOnRemove();                                            // src: client.dll:0x7f1f30
    int32_t Simulate(void* pController, IDissolvePhysicsObject* pObject, float flDeltaTime, Vector& linear, Vector& angular) override; // src: client.dll:0x7f1ff0
};
static_assert(offsetof(C_EntityDissolve, m_flStartTime) == 0x6f0, "C_EntityDissolve::m_flStartTime");
static_assert(offsetof(C_EntityDissolve, m_flNextSparkTime) == 0x70c, "C_EntityDissolve::m_flNextSparkTime");
static_assert(offsetof(C_EntityDissolve, m_vDissolverOrigin) == 0x714, "C_EntityDissolve::m_vDissolverOrigin");
static_assert(offsetof(C_EntityDissolve, m_bLinkedToServerEnt) == 0x725, "C_EntityDissolve::m_bLinkedToServerEnt");
static_assert(offsetof(C_EntityDissolve, m_pMotionController) == 0x728, "C_EntityDissolve::m_pMotionController");
static_assert(sizeof(C_EntityDissolve) == 1840, "C_EntityDissolve size");
