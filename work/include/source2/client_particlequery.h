#pragma once
// src: RTTI (.?AVCParticleSystemQuery@@, .?AVIParticleSystemQuery@@ in client.dll)
// Canonical Source 2 CParticleSystemQuery header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

class FourRays;          // public SDK mathlib/ssemath.h
struct RayTracingResult; // public SDK raytrace.h

struct CPsqVec3 {
    float x;
    float y;
    float z;

    CPsqVec3() {}
    CPsqVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CPsqVec3& operator=(const CPsqVec3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
static_assert(sizeof(CPsqVec3) == 0x0c, "CPsqVec3 size");

struct CPsqPodVec3 {
    float x;
    float y;
    float z;
};
static_assert(sizeof(CPsqPodVec3) == 0x0c, "CPsqPodVec3 size");

struct CPsqHandleArg {
    uint64_t m_nVal;
    CPsqHandleArg(const CPsqHandleArg& o) : m_nVal(o.m_nVal) {}
};
static_assert(sizeof(CPsqHandleArg) == 0x08, "CPsqHandleArg size");

struct CPsqTransform48 {
    float m_flData[12];
};
static_assert(sizeof(CPsqTransform48) == 0x30, "CPsqTransform48 size");

struct CPsqSceneNode {
    uint8_t m_Opaque00[0x10];    // +0x000..+0x010 // RULE-EXCEPTION: filler-member, opaque scene node header
    CPsqTransform48 m_Transform; // +0x010..+0x040
    uint8_t m_Opaque40[0xf4];    // +0x040..+0x134 // RULE-EXCEPTION: filler-member, opaque scene node mid fields before m_bDirty (+0x134)
    bool m_bDirty;               // +0x134
    uint8_t m_Opaque135[0x1b];   // +0x135..+0x150 // RULE-EXCEPTION: filler-member, opaque scene node gap before m_DirtyCheck (+0x150)
    uint32_t m_DirtyCheck;       // +0x150

    void UpdateWorldSpace(); // src: client.dll:0x719170
};
static_assert(offsetof(CPsqSceneNode, m_Transform) == 0x10, "CPsqSceneNode::m_Transform");
static_assert(offsetof(CPsqSceneNode, m_bDirty) == 0x134, "CPsqSceneNode::m_bDirty");
static_assert(offsetof(CPsqSceneNode, m_DirtyCheck) == 0x150, "CPsqSceneNode::m_DirtyCheck");

class CPsqEntity {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184();
    virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194();
    virtual void GetRenderBounds(CPsqVec3* pMins, CPsqVec3* pMaxs); // slot 195 (+0x618)

    uint8_t m_Opaque08[0x280];   // +0x008..+0x288 // RULE-EXCEPTION: filler-member, opaque entity prefix before m_pSceneNode (+0x288)
    CPsqSceneNode* m_pSceneNode; // +0x288
};
static_assert(offsetof(CPsqEntity, m_pSceneNode) == 0x288, "CPsqEntity::m_pSceneNode");

struct CPsqEntityIdentity {
    CPsqEntity* m_pEntity;     // +0x00
    void* m_pClass;            // +0x08
    uint32_t m_nHandle;        // +0x10
    uint8_t m_Opaque14[0x64];  // +0x14..+0x78 // RULE-EXCEPTION: filler-member, opaque CEntityIdentity tail
};
static_assert(offsetof(CPsqEntityIdentity, m_nHandle) == 0x10, "CPsqEntityIdentity::m_nHandle");
static_assert(sizeof(CPsqEntityIdentity) == 0x78, "CPsqEntityIdentity size");

struct CPsqEntityList {
    void* m_pReserved00;               // +0x00
    CPsqEntityIdentity* m_pChunks[64]; // +0x08

    CPsqEntityIdentity* GetIdentity(uint32_t nIdx) const {
        uint32_t nChunk = nIdx >> 9;
        if (nChunk >= 64u) {
            return nullptr;
        }
        CPsqEntityIdentity* pChunk = m_pChunks[nChunk];
        if (!pChunk) {
            return nullptr;
        }
        return &pChunk[nIdx & 0x1FFu];
    }
};

class IPsqParticleCollection {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual bool HasControlPointObject(int32_t nCP);     // slot 14 (+0x70)
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual uint64_t GetControlPointObject(int32_t nCP); // slot 23 (+0xb8)
};

struct ResourceBindingBase_t; // resource_strong_handle.h
typedef const ResourceBindingBase_t* ResourceHandle_t;
typedef void* PsqSceneObjectHandle_t; // guess: name; passed on by CParticleSystemQuery slot 38

class IPsqSceneSystem {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual int32_t TraceScene(
        void* pA, CPsqHandleArg hHandle, void* pB,
        float f4, void* p5, float f6, float f7, float f8,
        CPsqPodVec3 v9,
        float f10, float f11, float f12, float f13, float f14, void* p15); // slot 95 (+0x2f8)
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void QuerySceneObjectMaterial(PsqSceneObjectHandle_t* phObject, ResourceHandle_t* phMaterial, int32_t* pFlags,
                                          void** ppFirst, void** ppSecond); // slot 115 (+0x398) guess: name
};

extern CPsqVec3 g_PsqVecZero;                              // src: client.dll:0x111d0b0
extern CPsqEntityList* g_pPsqEntityList;                   // src: client.dll:0x1131258
extern uint32_t g_PsqDirtyContext;                         // src: client.dll:0x104a860
extern alignas(16) CPsqTransform48 g_PsqIdentityTransform; // src: client.dll:0x104a820
extern IPsqSceneSystem* g_pPsqSceneSystem;                 // src: client.dll:0x111be68

extern bool PsqCheckSceneNodeDirty(void* pNodeDirty, void* pCtx); // src: client.dll:0x090880

inline CPsqEntity* PsqLookupEntityByHandle(uint32_t hEntity) {
    if (hEntity > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntIdx = hEntity & 0x7FFFu;
    CPsqEntityIdentity* pIdent = g_pPsqEntityList->GetIdentity(nEntIdx);
    if (!pIdent || pIdent->m_nHandle != hEntity) {
        return nullptr;
    }
    return pIdent->m_pEntity;
}

// guess: names; the 64-bit result of CParticleSystemQuery slot 36: two string hashes, both -1 when there is none.
struct PsqSoundEventField_t {
    uint32_t m_nEventHash; // +0x00
    uint32_t m_nFieldHash; // +0x04

    PsqSoundEventField_t() : m_nEventHash(~0u), m_nFieldHash(~0u) {}
    PsqSoundEventField_t(const char* pszEvent, const char* pszField, void* pFieldOut);
};
static_assert(sizeof(PsqSoundEventField_t) == 0x08, "PsqSoundEventField_t size");

class IParticleSystemQuery {
public:
    virtual ~IParticleSystemQuery();
};

struct HSequence;
class Vector;
class C_BaseEntity;
struct matrix3x4_t;
// guess: names; the result of CParticleSystemQuery slot 21 (client.dll:0x86e040)
struct PsqControlPointModel_t {
    ResourceHandle_t m_hModel;  // +0x00
    uint64_t m_nMeshGroupMask;  // +0x08 all bits set when it is not known
};
struct ModelHitBoxInfo_t; // public SDK particles/particles.h: two corners of a box and its transform

class CParticleSystemQuery : public IParticleSystemQuery {
public:
    bool GetEntityTransform(uint32_t hEntity, CPsqTransform48* pOut);
    int32_t TraceScene(
        void* pA, CPsqHandleArg hHandle, void* pB,
        float f4, void* p5, float f6, float f7, float f8,
        CPsqPodVec3 v9,
        float f10, float f11, float f12, float f13, float f14, void* p15);
    void GetControlPointBoundsAndTransform(IPsqParticleCollection* pParticles, int32_t nCP, CPsqVec3* pMins, CPsqVec3* pMaxs, CPsqTransform48* pOutTransform);
    void TraceAgainstRayTraceEnv(int32_t nEnvironment, const FourRays& rays, __m128 TMin, __m128 TMax,
                                 RayTracingResult* pResultOut, int32_t nSkipId) const; // vtable slot 9 (+0x48): client.dll:0x86ddb0 (Source SDK name)
    HSequence SelectActivitySequence(const ResourceHandle_t& hModel, const char* pszActivity); // vtable slot 17 (+0x88): client.dll:0x86ec00, server.dll:0x89e100 guess: name
    PsqSoundEventField_t FindSoundEventField(const char* pszEvent, const char* pszField, void* pFieldOut); // vtable slot 36 (+0x120): client.dll:0x86ed30 guess: name
    bool GetSceneObjectMaterial(const PsqSceneObjectHandle_t& hObject, ResourceHandle_t* pMaterialOut); // vtable slot 38 (+0x130): client.dll:0x86ef20 guess: name
    CPsqPodVec3 GetTimeOfDayValue(int32_t nKey, const CPsqPodVec3& vecDefault); // vtable slot 39 (+0x138): client.dll:0x86c0c0 guess: name

    // The entity of a control point. Names: public SDK particles/particles.h IParticleSystemQuery where they have no tag.
    bool GetHitBoxTransform(IPsqParticleCollection* pParticles, int nControlPointNumber, const char* pszHitboxSet, int nHitbox, matrix3x4_t* pTransform); // vtable slot 6 (+0x30): client.dll:0x86d120 guess: name and arguments
    int GetControllingObjectHitBoxInfo(IPsqParticleCollection* pParticles, int nControlPointNumber, int nBufSize, ModelHitBoxInfo_t* pHitBoxOutputBuffer); // vtable slot 7 (+0x38): client.dll:0x86d2f0
    void GetControllingObjectOBBox(IPsqParticleCollection* pParticles, int nControlPointNumber, Vector* pMins, Vector* pMaxs); // vtable slot 8 (+0x40): client.dll:0x86daa0
    C_BaseEntity* GetControllingObject(IPsqParticleCollection* pParticles, int nControlPointNumber); // vtable slot 14 (+0x70): client.dll:0x86cab0 guess: name
    HSequence GetControllingObjectSequence(IPsqParticleCollection* pParticles, int nControlPointNumber, float* pflSequenceTime); // vtable slot 18 (+0x90): client.dll:0x86e1f0 guess: name
    void GetControllingObjectModel(IPsqParticleCollection* pParticles, int nControlPointNumber, int nWantModel, int nUnused, PsqControlPointModel_t* pModelOut); // vtable slot 21 (+0xa8): client.dll:0x86e040 guess: name and arguments
    float GetControllingObjectScale(IPsqParticleCollection* pParticles, int nControlPointNumber); // vtable slot 19 (+0x98): client.dll:0x86e390 guess: name
    bool IsBoxVisible(const Vector* pBox); // vtable slot 52 (+0x1a0): client.dll:0x86f010 guess: name; the two corners of a box

    // guess: names and parameter names
    void ShakeScreenAtPosition(const Vector& vecPosition, float flAmplitude, float flFrequency, float flDuration, float flRadius); // vtable slot 32 (+0x100): client.dll:0x86e620
    void ShakeScreenOfControlPoint(const Vector& vecPosition, float flAmplitude, float flFrequency, float flDuration,
                                   IPsqParticleCollection* pParticles, int nControlPointNumber); // vtable slot 33 (+0x108): client.dll:0x86e880

    float GetSoundEventFieldFloat(int32_t nField, uint16_t nEvent); // vtable slot 37 (+0x128): client.dll:0x86edc0 guess: name

    int32_t m_nMode; // +0x08 guess: name, as in the server class; the screen is shaken only when it is 0
};
