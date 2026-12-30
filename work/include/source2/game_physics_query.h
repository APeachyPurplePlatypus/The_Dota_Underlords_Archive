#pragma once
// The ray and the physics-world queries under the game's trace functions (client.dll:0x70e630 and its helpers).
// src: public Source SDK 2013 public/cmodel.h (Ray_t: member order, Init); client.dll:0x761f30 (Init inlined),
//      0x711510 / 0x711a60 (readers), 0x711da0 (PhysicsTrace_t readers).
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "gamemovement.h"
#include "model_state_physics.h"

// guess: SIMD members. The public SDK's VectorAligned is four plain floats; this build computes on all lanes at once.
class VectorAligned {
public:
    VectorAligned() {}
    VectorAligned(const Vector& v) : m_vec(_mm_setr_ps(v.x, v.y, v.z, 0.0f)) {}
    explicit VectorAligned(__m128 v) : m_vec(v) {}

    float X() const { return _mm_cvtss_f32(m_vec); }
    float Y() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_vec, m_vec, _MM_SHUFFLE(1, 1, 1, 1))); }
    float Z() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_vec, m_vec, _MM_SHUFFLE(2, 2, 2, 2))); }
    Vector AsVector() const { return Vector(X(), Y(), Z()); }

    VectorAligned& operator*=(float fl)
    {
        m_vec = _mm_mul_ps(m_vec, _mm_set1_ps(fl));
        return *this;
    }

    // public SDK mathlib/ssemath.h Dot3SIMD
    float LengthSqr() const
    {
        __m128 m = _mm_mul_ps(m_vec, m_vec);
        return _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(m, m, _MM_SHUFFLE(0, 0, 0, 0)), _mm_shuffle_ps(m, m, _MM_SHUFFLE(1, 1, 1, 1))),
                                        _mm_shuffle_ps(m, m, _MM_SHUFFLE(2, 2, 2, 2))));
    }

    __m128 m_vec;
};
static_assert(sizeof(VectorAligned) == 0x10, "VectorAligned size");

struct Ray_t {
    VectorAligned m_Start;       // +0x00 starting point, centered within the extents
    VectorAligned m_Delta;       // +0x10 direction + length of the ray
    VectorAligned m_StartOffset; // +0x20 add this to m_Start to get the actual ray start
    VectorAligned m_Extents;     // +0x30 describes an axis aligned box extruded along a ray
    float m_flRadius;            // +0x40 // guess: name (0x711a60 hands it to the ray cast)
    bool m_IsRay;                // +0x44 are the extents zero?
    bool m_IsSwept;              // +0x45 is delta != 0?

    void Init(const Vector& start, const Vector& end, const Vector& mins, const Vector& maxs)
    {
        m_Delta = VectorAligned(end - start);
        m_flRadius = 0.0f;
        m_IsSwept = (m_Delta.LengthSqr() != 0);

        m_Extents = VectorAligned(maxs - mins);
        m_Extents *= 0.5f;
        m_IsRay = (m_Extents.LengthSqr() < 1e-6);

        // Offset m_Start to be in the center of the box...
        m_StartOffset = VectorAligned(mins + maxs);
        m_StartOffset *= 0.5f;
        m_Start = VectorAligned(Vector(start.x + m_StartOffset.X(), start.y + m_StartOffset.Y(), start.z + m_StartOffset.Z()));
        m_StartOffset *= -1.0f;
    }
};
static_assert(sizeof(Ray_t) == 0x50, "Ray_t size");

// What a query collides with. ITraceFilter holds one at +0x08 (client.dll:0x70e6ac). // guess: names
enum {
    RNQUERY_OBJECTS_STATIC = 1,
    RNQUERY_OBJECTS_DYNAMIC = 2,
    RNQUERY_OBJECTS_ALL = RNQUERY_OBJECTS_STATIC | RNQUERY_OBJECTS_DYNAMIC,
};
struct RnQueryAttr_t {
    uint64_t m_nInteractsWith;    // +0x00 (TestPlayerPosition 0x857c4e stores the solid mask)
    uint64_t m_nInteractsExclude; // +0x08
    uint64_t m_nInteractsAs;      // +0x10
    uint64_t m_nUnknown18;        // +0x18 // guess: entity ids or groups; only copied here
    uint32_t m_nObjectSetMask;    // +0x20 RNQUERY_OBJECTS_*
};
static_assert(sizeof(RnQueryAttr_t) == 0x28, "RnQueryAttr_t size");

// guess: class names; only the slots the queries use.
// public Source SDK vphysics_interface.h IPhysicsFrictionSnapshot. The Source 2 class has one more slot (0) before IsValid.
class IPhysicsBody;
class IPhysicsFrictionSnapshot {
public:
    virtual ~IPhysicsFrictionSnapshot();         // slot 0 (+0x00)
    virtual bool IsValid();                      // slot 1 (+0x08) server.dll:0x926dc4
    virtual IPhysicsBody* GetObject(int nIndex); // slot 2 (+0x10) server.dll:0x926ddb
    virtual int GetMaterial(int nIndex);         // slot 3 (+0x18) public Source SDK vphysics_interface.h
    virtual void GetContactPoint(Vector& out);   // slot 4 (+0x20) public Source SDK vphysics_interface.h
    virtual void GetSurfaceNormal(Vector& out);  // slot 5 (+0x28) public Source SDK vphysics_interface.h
    virtual float GetNormalForce();              // slot 6 (+0x30) public Source SDK vphysics_interface.h
    virtual float GetEnergyAbsorbed();           // slot 7 (+0x38) public Source SDK vphysics_interface.h
    virtual void RecomputeFriction();            // slot 8 (+0x40) public Source SDK vphysics_interface.h
    virtual void ClearFrictionForce();           // slot 9 (+0x48) public Source SDK vphysics_interface.h
    virtual void MarkContactForDelete();         // slot 10 (+0x50) public Source SDK vphysics_interface.h
    virtual void NextFrictionData();             // slot 11 (+0x58) server.dll:0x926e5d
};

class IPhysicsShape;
class Quaternion;

struct RnShapeMaterial_t { // guess: name and field names; 24-byte shape material modified by server.dll:0x920940
    float m_flDensity;                                  // +0x00
    float m_flFriction;                                 // +0x04 (set to 0.1f in server.dll:0x920b22)
    float m_flRestitution;                              // +0x08 (set to 0.0f in server.dll:0x920b22)
    float m_flRollingResistance;                        // +0x0c
    const CPhysSurfaceProperties* m_pSurfaceProperties; // +0x10 (server.dll:0x74f6e8, client.dll:0x70d558)
};
static_assert(offsetof(RnShapeMaterial_t, m_pSurfaceProperties) == 0x10, "RnShapeMaterial_t::m_pSurfaceProperties");
static_assert(sizeof(RnShapeMaterial_t) == 0x18, "RnShapeMaterial_t size");

class IPhysicsBody {
public:
    virtual void PbSlot0(); virtual void PbSlot1(); virtual void PbSlot2(); virtual void SetMotionType(int nMotionType); /* slot 3 (+0x18) server.dll:0x9201eb; guess: name */ virtual void PbSlot4(); virtual int GetShapeCount(); /* slot 5 (+0x28) server.dll:0x920ae7; guess: name */
    virtual void PbSlot6(); virtual IPhysicsShape* GetShape(int nIndex); /* slot 7 (+0x38) server.dll:0x920af8; guess: name */ virtual void PbSlot8(); virtual void PbSlot9(); virtual void PbSlot10(); virtual void PbSlot11();
    virtual void PbSlot12(); virtual void PbSlot13(); virtual void PbSlot14(); virtual void PbSlot15(); virtual void PbSlot16(); virtual void PbSlot17();
    virtual void PbSlot18(); virtual void PbSlot19(); virtual void PbSlot20(); virtual void PbSlot21(); virtual void PbSlot22(); virtual void EnableGravity(bool bEnable); /* slot 23 (+0xb8) server.dll:0x920adb; public Source SDK IPhysicsObject name */
    virtual void PbSlot24(); virtual void PbSlot25(); virtual void PbSlot26(); virtual float GetMass(); /* slot 27 (+0xd8) server.dll:0x7bcbb7; public Source SDK IPhysicsObject name */ virtual void PbSlot28(); virtual void PbSlot29();
    virtual void PbSlot30(); virtual void PbSlot31(); virtual void PbSlot32(); virtual void PbSlot33(); virtual void PbSlot34(); virtual void PbSlot35();
    virtual void PbSlot36(); virtual void PbSlot37(); virtual void PbSlot38(); virtual void PbSlot39(); virtual void PbSlot40(); virtual void PbSlot41();
    virtual void PbSlot42(); virtual void PbSlot43(); virtual void PbSlot44(); virtual void PbSlot45(); virtual void PbSlot46(); virtual void PbSlot47();
    virtual void SetPosition(const Vector& vPos); /* slot 48 (+0x180) server.dll:0x92020f; guess: name */ virtual Vector GetPosition(); /* slot 49 (+0x188) client.dll:0x8768ba; guess: name */ virtual void SetOrientation(const Quaternion& qOrient); /* slot 50 (+0x190) server.dll:0x920280; guess: name */ virtual Quaternion GetOrientation(); /* slot 51 (+0x198) client.dll:0x8768ea; guess: name */ virtual void PbSlot52(); virtual void PbSlot53();
    virtual void PbSlot54(); virtual void PbSlot55(); virtual void PbSlot56(); virtual void PbSlot57(); virtual void PbSlot58(); virtual void PbSlot59();
    virtual void PbSlot60(); virtual void PbSlot61(); virtual void PbSlot62(); virtual void PbSlot63(); virtual void PbSlot64(); virtual void PbSlot65();
    virtual void PbSlot66(); virtual Vector GetAngularVelocity(); /* slot 67 (+0x218) client.dll:0x876898; public Source SDK IPhysicsObject name */ virtual void PbSlot68(); virtual void PbSlot69(); virtual void PbSlot70(); virtual void PbSlot71();
    virtual void ApplyForceCenter(const Vector& vecForce); /* slot 72 (+0x240): called at server.dll:0x81b64a; name: guess, IPhysicsObject of the public Source SDK */ virtual void PbSlot73(); virtual void PbSlot74(); virtual void PbSlot75(); virtual void PbSlot76(); virtual void PbSlot77();
    virtual void PbSlot78(); virtual void PbSlot79(); virtual void PbSlot80(); virtual void PbSlot81(); virtual void PbSlot82(); virtual void PbSlot83();
    virtual void PbSlot84(); virtual void PbSlot85(); virtual void PbSlot86(); virtual void PbSlot87(); virtual void PbSlot88(); virtual void PbSlot89();
    virtual void PbSlot90(); virtual void PbSlot91(); virtual void PbSlot92(); virtual void PbSlot93(); virtual void PbSlot94(); virtual void PbSlot95();
    virtual void PbSlot96(); virtual void PbSlot97(); virtual void PbSlot98(); virtual void DisableCollisions(); /* slot 99 (+0x318) server.dll:0x920290; guess: name */ virtual void PbSlot100(); virtual void PbSlot101();
    virtual void PbSlot102(); virtual void PbSlot103(); virtual void PbSlot104(); virtual void PbSlot105(); virtual void PbSlot106(); virtual void PbSlot107();
    virtual void PbSlot108(); virtual void PbSlot109(); virtual void PbSlot110(); virtual void PbSlot111(); virtual void PbSlot112(); virtual void PbSlot113();
    virtual void PbSlot114(); virtual void PbSlot115(); virtual void PbSlot116(); virtual void PbSlot117(); virtual void PbSlot118(); virtual void PbSlot119();
    virtual void PbSlot120(); virtual void PbSlot121(); virtual void PbSlot122(); virtual void PbSlot123(); virtual void PbSlot124(); virtual void PbSlot125();
    virtual void PbSlot126(); virtual void PbSlot127(); virtual void PbSlot128(); virtual void PbSlot129(); virtual void PbSlot130(); virtual void PbSlot131();
    virtual void PbSlot132(); virtual void PbSlot133(); virtual void PbSlot134(); virtual void PbSlot135(); virtual uint32_t GetGameFlags(); /* slot 136 (+0x440) server.dll:0x705744; public Source SDK vphysics_interface.h */ virtual void PbSlot137();
    virtual void PbSlot138(); virtual void PbSlot139();
    virtual uint32_t GetEntityHandle(); // slot 140 (+0x460) client.dll:0x711ddf
    virtual void PbSlot141(); virtual void PbSlot142(); virtual void PbSlot143(); virtual void PbSlot144(); virtual void PbSlot145(); virtual void PbSlot146();
    virtual void PbSlot147(); virtual void PbSlot148(); virtual void PbSlot149(); virtual void PbSlot150(); virtual void PbSlot151(); virtual void PbSlot152();
    virtual void SetDebugName(const char* pszName); /* slot 153 (+0x4c8) server.dll:0x9202bf; guess: name */ virtual void PbSlot154(); virtual void PbSlot155(); virtual void PbSlot156(); virtual void PbSlot157(); virtual void PbSlot158();
    virtual bool IsAsleep(); /* slot 159 (+0x4f8) server.dll:0x805c95; public Source SDK IPhysicsObject name */ virtual void PbSlot160(); virtual void PbSlot161(); virtual void PbSlot162(); virtual void PbSlot163(); virtual void PbSlot164();
    virtual void PbSlot165(); virtual void PbSlot166(); virtual void PbSlot167(); virtual void PbSlot168(); virtual void PbSlot169(); virtual void PbSlot170();
    virtual void PbSlot171(); virtual void PbSlot172(); virtual void PbSlot173(); virtual void PbSlot174(); virtual void PbSlot175(); virtual void PbSlot176();
    virtual void PbSlot177(); virtual void PbSlot178(); virtual void PbSlot179(); virtual void PbSlot180(); virtual void PbSlot181(); virtual void PbSlot182();
    virtual void PbSlot183(); virtual void PbSlot184(); virtual void PbSlot185(); virtual Vector GetLinearVelocity(); /* slot 186 (+0x5d0) server.dll:0x7bcb8e guess: name */ virtual void PbSlot187(); virtual void PbSlot188();
    virtual void PbSlot189(); virtual void PbSlot190(); virtual void PbSlot191(); virtual void PbSlot192(); virtual void PbSlot193(); virtual void PbSlot194();
    virtual void PbSlot195(); virtual void PbSlot196(); virtual void PbSlot197(); virtual void PbSlot198(); virtual void PbSlot199(); virtual void PbSlot200();
    virtual void PbSlot201();
    virtual void PbSlot202(); // slot 202 (+0x650) called on the first part before a player is simulated (client.dll:0x7df935)
    virtual void PbSlot203(); virtual void PbSlot204(); virtual void PbSlot205(); virtual void PbSlot206(); virtual void PbSlot207();
    virtual IPhysicsFrictionSnapshot* CreateFrictionSnapshot();                    // slot 208 (+0x680) server.dll:0x926db5; public Source SDK IPhysicsObject
    virtual void DestroyFrictionSnapshot(IPhysicsFrictionSnapshot* pSnapshot);     // slot 209 (+0x688) server.dll:0x926e7a; public Source SDK IPhysicsObject
};

class IPhysicsShape {
public:
    virtual void PsSlot0(); virtual void PsSlot1(); virtual void PsSlot2(); virtual void PsSlot3(); virtual void PsSlot4(); virtual void PsSlot5();
    virtual void PsSlot6(); virtual void PsSlot7(); virtual void PsSlot8(); virtual void PsSlot9();
    virtual void SetMaterial(const RnShapeMaterial_t& material); // slot 10 (+0x50) server.dll:0x920b2e; guess: name
    virtual const RnShapeMaterial_t* GetMaterial();              // slot 11 (+0x58) server.dll:0x920b04; guess: name
    virtual void PsSlot12(); virtual void PsSlot13(); virtual void PsSlot14(); virtual void PsSlot15();
    virtual const RnCollisionAttr_t* GetCollisionAttr(); // slot 16 (+0x80) client.dll:0x711def
};

// Shape-cast hit result initialized by server.dll:0x750ca0 and converted to CGameTrace by server.dll:0x74f5f0 / client.dll:0x70d460. // guess: struct and member names
struct PhysicsShapeCastResult_t {
    IPhysicsBody* m_pHitBody;   // +0x00
    IPhysicsShape* m_pHitShape; // +0x08
    float m_flFraction;         // +0x10
    int32_t m_nTriangle;        // +0x14
    Vector m_vHitPoint;         // +0x18
    Vector m_vHitNormal;        // +0x24
};
static_assert(sizeof(PhysicsShapeCastResult_t) == 0x30, "PhysicsShapeCastResult_t size");

// One hit of a physics-world query. // guess: member names
struct PhysicsTrace_t {
    PhysicsTrace_t()
        : m_pHitBody(nullptr), m_pHitShape(nullptr), m_vHitPoint(0, 0, 0), m_vHitNormal(0, 0, 0), m_flHitOffset(0.0f), m_flFraction(1.0f),
          m_bStartInSolid(false), m_pSurfaceProperties(nullptr), m_nTriangle(-1)
    {
    }

    IPhysicsBody* m_pHitBody;                           // +0x00
    IPhysicsShape* m_pHitShape;                         // +0x08
    Vector m_vHitPoint;                                 // +0x10
    Vector m_vHitNormal;                                // +0x1c
    float m_flHitOffset;                                // +0x28
    float m_flFraction;                                 // +0x2c
    bool m_bStartInSolid;                               // +0x30
    const CPhysSurfaceProperties* m_pSurfaceProperties; // +0x38
    int32_t m_nTriangle;                                // +0x40
};
static_assert(sizeof(PhysicsTrace_t) == 0x48, "PhysicsTrace_t size");

typedef CUtlVectorFixedGrowable<PhysicsTrace_t, 128> PhysicsTraceList_t;

// guess: class and slot names
class IPhysicsQueryWorld {
public:
    virtual void PwSlot0(); virtual void PwSlot1(); virtual void PwSlot2(); virtual void PwSlot3(); virtual void PwSlot4(); virtual void PwSlot5();
    virtual void PwSlot6(); virtual void PwSlot7(); virtual void PwSlot8(); virtual void PwSlot9(); virtual void PwSlot10(); virtual void PwSlot11();
    virtual void PwSlot12(); virtual void PwSlot13(); virtual void PwSlot14(); virtual void PwSlot15(); virtual void PwSlot16(); virtual void PwSlot17();
    virtual void PwSlot18(); virtual void PwSlot19(); virtual void PwSlot20(); virtual void PwSlot21(); virtual void PwSlot22(); virtual void PwSlot23();
    virtual void PwSlot24(); virtual void PwSlot25(); virtual void PwSlot26(); virtual void PwSlot27(); virtual void PwSlot28(); virtual void PwSlot29();
    virtual void PwSlot30(); virtual void PwSlot31(); virtual void PwSlot32(); virtual void PwSlot33(); virtual void PwSlot34(); virtual void PwSlot35();
    virtual void PwSlot36(); virtual void PwSlot37(); virtual void PwSlot38(); virtual void PwSlot39(); virtual void PwSlot40(); virtual void PwSlot41();
    virtual void PwSlot42(); virtual void PwSlot43(); virtual void PwSlot44(); virtual void PwSlot45(); virtual void PwSlot46(); virtual void PwSlot47();
    virtual void PwSlot48(); virtual void PwSlot49(); virtual void PwSlot50(); virtual void PwSlot51(); virtual void PwSlot52(); virtual void PwSlot53();
    virtual void PwSlot54(); virtual void PwSlot55(); virtual void PwSlot56(); virtual void PwSlot57(); virtual void PwSlot58(); virtual void PwSlot59();
    virtual void PwSlot60(); virtual void PwSlot61(); virtual void PwSlot62(); virtual void PwSlot63(); virtual void PwSlot64(); virtual void PwSlot65();
    virtual void PwSlot66(); virtual void PwSlot67(); virtual void PwSlot68(); virtual void PwSlot69(); virtual void PwSlot70(); virtual void PwSlot71();
    virtual void PwSlot72(); virtual void PwSlot73(); virtual void PwSlot74(); virtual void PwSlot75(); virtual void PwSlot76(); virtual void PwSlot77();
    virtual void PwSlot78(); virtual void PwSlot79(); virtual void PwSlot80(); virtual void PwSlot81(); virtual void PwSlot82(); virtual void PwSlot83();
    virtual void PwSlot84(); virtual void PwSlot85(); virtual void PwSlot86(); virtual void PwSlot87(); virtual void PwSlot88(); virtual void PwSlot89();
    virtual void PwSlot90(); virtual void PwSlot91(); virtual void PwSlot92(); virtual void PwSlot93(); virtual void PwSlot94(); virtual void PwSlot95();
    virtual void PwSlot96(); virtual void PwSlot97(); virtual void PwSlot98(); virtual void PwSlot99(); virtual void PwSlot100(); virtual void PwSlot101();
    virtual void PwSlot102(); virtual void PwSlot103(); virtual void PwSlot104(); virtual void PwSlot105(); virtual void PwSlot106(); virtual void PwSlot107();
    virtual void PwSlot108(); virtual void PwSlot109(); virtual void PwSlot110(); virtual void PwSlot111(); virtual void PwSlot112(); virtual void PwSlot113();
    virtual void PwSlot114(); virtual void PwSlot115(); virtual void PwSlot116(); virtual void PwSlot117(); virtual void PwSlot118(); virtual void PwSlot119();
    virtual void PwSlot120(); virtual void PwSlot121(); virtual void PwSlot122(); virtual void PwSlot123(); virtual void PwSlot124(); virtual void PwSlot125();
    virtual void PwSlot126();
    virtual void CastRayMultiple(PhysicsTraceList_t& results, const Vector& vStart, const Vector& vDelta, float flRadius, const RnQueryAttr_t* pAttr);           // slot 127 (+0x3f8) client.dll:0x711b60
    virtual void CastBoxSingle(PhysicsTrace_t& result, const Vector& vStart, const Vector& vDelta, const Vector& vExtents, const RnQueryAttr_t* pAttr);          // slot 128 (+0x400) client.dll:0x71168a
    virtual void CastBoxMultiple(PhysicsTraceList_t& results, const Vector& vStart, const Vector& vDelta, const Vector& vExtents, const RnQueryAttr_t* pAttr); // slot 129 (+0x408) client.dll:0x711813
};
extern IPhysicsQueryWorld* g_pPhysicsQueryWorld; // src: client.dll:0x1142060 // guess: name

// guess: struct and member names; field access verified at server.dll:0x754c54..0x754dfd.
struct PhysicsQueryHit_t {
    PhysicsQueryHit_t()
        : m_pHitBody(nullptr)
        , m_pHitShape(nullptr)
        , m_flFraction(1.0f)
        , m_nTriangle(-1) {
    }

    IPhysicsBody* m_pHitBody;   // +0x00
    IPhysicsShape* m_pHitShape; // +0x08
    float m_flFraction;         // +0x10
    int32_t m_nTriangle;        // +0x14
};
static_assert(sizeof(PhysicsQueryHit_t) == 0x18, "PhysicsQueryHit_t size");

class CTraceFilter;

// guess: class and function names. None of the functions reads its object.
class CGamePhysicsQuery {
public:
    bool TraceBox(const Ray_t& ray, const RnQueryAttr_t& attr, PhysicsTraceList_t& results); // src: client.dll:0x711510
    bool InitGameTrace(CGameTrace* pTrace, const Vector& vStart, const Vector& vDelta, const PhysicsTrace_t& hit); // src: client.dll:0x711da0
    PhysicsQueryHit_t FilterQueryHits(const Vector& vStart, const Vector& vEnd, CTraceFilter* pFilter, CUtlVector<PhysicsQueryHit_t>& hits); // src: server.dll:0x754bf0, client.dll:0x711f70
};
