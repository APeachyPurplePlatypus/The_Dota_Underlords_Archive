// src: RTTI (.?AVC_BasePlayer@@ in client.dll); public Source SDK 2013 gamerules.cpp / c_baseplayer.cpp
//      view offset lookup via g_pGameRules->GetViewVectors() (client.dll:0x7dd1c0, 324 B).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct PlayerViewVectorsExt_t {
    Vector m_vView;             // +0x00
    Vector m_vHullMin;          // +0x0c
    Vector m_vHullMax;          // +0x18
    Vector m_vDuckHullMin;      // +0x24
    Vector m_vDuckHullMax;      // +0x30
    Vector m_vDuckView;         // +0x3c
    Vector m_vObsHullMin;       // +0x48
    Vector m_vObsHullMax;       // +0x54
    Vector m_vDeadViewHeight;   // +0x60
};
static_assert(offsetof(PlayerViewVectorsExt_t, m_vDuckView) == 0x3c, "m_vDuckView");
static_assert(offsetof(PlayerViewVectorsExt_t, m_vDeadViewHeight) == 0x60, "m_vDeadViewHeight");

class IViewVectorGameRules {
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
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual const PlayerViewVectorsExt_t* GetViewVectors(); // slot 39 (+0x138)
};

extern IViewVectorGameRules* g_pGameRulesView;        // src: client.dll:0x118eac0
extern PlayerViewVectorsExt_t g_DefaultViewVecsExt;   // src: client.dll:0x10b50c0

struct ViewOffsetConVarValue_t {
    uint8_t m_Opaque00[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before int value (+0x58)
    int32_t m_nValue;         // +0x58
};
extern ViewOffsetConVarValue_t* g_pViewOffsetCvar;    // src: client.dll:0x1166338

class C_BaseEntity_ViewOffset : public C_BaseEntity {
public:
    bool CallIsAlive() {
        typedef bool (*Fn)(C_BaseEntity_ViewOffset*);
        return (*reinterpret_cast<Fn* const*>(this))[0x498 / 8](this);
    }
};

static inline const PlayerViewVectorsExt_t* ActiveViewVectors() {
    if (g_pGameRulesView) {
        return g_pGameRulesView->GetViewVectors();
    }
    return &g_DefaultViewVecsExt;
}

class C_BasePlayer_ViewOffsetHelper {
public:
    // src: guess - returns eye view offset vector for entity (client.dll:0x7dd1c0, 324 B)
    Vector GetEntityViewOffset(C_BaseEntity* pEnt);
};

// client.dll:0x7dd1c0 (324 B)
Vector C_BasePlayer_ViewOffsetHelper::GetEntityViewOffset(C_BaseEntity* pEnt) {
    if (pEnt && pEnt->IsPlayer() && static_cast<C_BaseEntity_ViewOffset*>(pEnt)->CallIsAlive()) {
        if (pEnt->m_fFlags & 2u) {
            return ActiveViewVectors()->m_vDuckView;
        }
        if (g_pViewOffsetCvar->m_nValue != 0) {
            const Vector& v = ActiveViewVectors()->m_vView;
            return Vector(v.x * 0.7f, v.y * 0.7f, v.z * 0.7f);
        }
        return ActiveViewVectors()->m_vView;
    }
    return ActiveViewVectors()->m_vDeadViewHeight;
}
