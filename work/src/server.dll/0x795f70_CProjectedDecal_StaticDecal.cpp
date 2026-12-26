// src: RTTI (.?AVCProjectedDecal@@, .?AVCBroadcastRecipientFilter@@, .?AVCRecipientFilter@@, .?AVIRecipientFilter@@,
//      .?AVCTempEntsSystem@@ in server.dll);
//      str ("SUB_Remove called on entity with health > 0\n");
//      schema (work/schemas/server.dll.json: CProjectedDecal 0x448 [m_nTexture +0x440, m_flDistance +0x444],
//              CBaseEntity 0x440 [m_pGameSceneNode +0x1a0, m_iHealth +0x200], CGameSceneNode 0x160);
//      datamap (server.dll:0x7958b0 names 0x795f70 CProjectedDecal::StaticDecal);
//      public Source SDK 2013 game/server/effects.cpp CProjectedDecal::StaticDecal & game/server/subs.cpp CBaseEntity::SUB_Remove;
//      server.dll:0x795f70 (363 B).
// Area: game | canonical recipe 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "include/w166_base_entity_netvars.h"
#include "source2/entityindex.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/kv3.h"

extern "C" {
__declspec(dllimport) void DevWarning(int nChannel, const char* pMsg, ...);
}

// src: RTTI (.?AVIRecipientFilter@@, .?AVCRecipientFilter@@, .?AVCBroadcastRecipientFilter@@);
//      public Source SDK 2013 public/irecipientfilter.h & game/server/recipientfilter.h.
class IRecipientFilter {
public:
    virtual ~IRecipientFilter() {}
};

class CRecipientFilter : public IRecipientFilter {
public:
    ~CRecipientFilter() override {}

    void MakeInitMessage() { m_bInitMessage = true; }

    uint32_t m_nFlags;       // +0x08
    bool m_bInitMessage;     // +0x0c
    CUtlVectorKV3<int32_t, CUtlMemoryFixedGrowableKV3<int32_t, 33>> m_Recipients; // +0x10..+0xb0
    uint32_t m_nReservedB0;  // +0xb0
    uint32_t m_nReservedB4;  // +0xb4
};
static_assert(sizeof(CRecipientFilter) == 0xb8, "CRecipientFilter size");

class CBroadcastRecipientFilter : public CRecipientFilter {
public:
    CBroadcastRecipientFilter(); // src: server.dll:0x3c7050
    ~CBroadcastRecipientFilter() override {}
};

class CModel;
template <class T> class CWeakHandle;

// src: RTTI (.?AVITempEntsSystem@@, .?AVCTempEntsSystem@@); mirrors source2/server_tempents.h slots 0..9
//      (cannot include server_tempents.h alongside w166_base_entity_netvars.h because it pulls server_entities.h).
class ITempEntsSystem {
public:
    virtual void Init();
    virtual bool SuppressTE(const IRecipientFilter& filter);
    virtual void ArmorRicochet(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir);
    virtual void BeamEntPoint(IRecipientFilter& filter, float delay, CEntityIndex startEntity, const Vector* start,
                  CEntityIndex endEntity, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed);
    virtual void BeamEnts(IRecipientFilter& filter, float delay, CEntityIndex startEntity, CEntityIndex endEntity,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed);
    virtual void BeamPoints(IRecipientFilter& filter, float delay, const Vector* start, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed);
    virtual void BeamRingPoint();
    virtual void BloodStream(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, int r, int g, int b, int a, int amount);
    virtual void BSPDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, const Vector* sAxis, uint32_t entity, uint32_t index);
    virtual void ProjectedDecal(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float distance, int index); // slot 9 (+0x48)
};

extern ITempEntsSystem g_TempEntsSystem;              // src: server.dll:0x11faf98
extern CGameEntitySystem* g_pGameEntitySystem;        // src: server.dll:0x12538a0

void Server_RemoveEntity(CGameEntitySystem* pEntitySystem, CBaseEntity* pEntity); // src: server.dll:0xb2b7e0

// ---- CProjectedDecal (schema server.dll.json: sizeof 0x448, 2 fields, base CPointEntity 0x440) ----
class CProjectedDecal : public CPointEntity {
public:
    void StaticDecal(); // src: server.dll:0x795f70 (363 B)

    int32_t m_nTexture; // +0x440
    float m_flDistance; // +0x444
};
static_assert(offsetof(CProjectedDecal, m_nTexture) == 0x440, "CProjectedDecal::m_nTexture");
static_assert(offsetof(CProjectedDecal, m_flDistance) == 0x444, "CProjectedDecal::m_flDistance");
static_assert(sizeof(CProjectedDecal) == 0x448, "CProjectedDecal size");

// server.dll:0x795f70 (363 B)
void CProjectedDecal::StaticDecal() {
    CBroadcastRecipientFilter filter;
    filter.MakeInitMessage();

    const QAngle& ang = m_pGameSceneNode->GetAbsAngles();
    const Vector& pos = m_pGameSceneNode->GetAbsOrigin();

    ITempEntsSystem* pTempEnts = &g_TempEntsSystem;
    pTempEnts->ProjectedDecal(filter, 0.0f, &pos, &ang, m_flDistance, m_nTexture);

    if (m_iHealth > 0) {
        m_iHealth = 0;
        DevWarning(2, "SUB_Remove called on entity with health > 0\n");
    }
    Server_RemoveEntity(g_pGameEntitySystem, this);
}
