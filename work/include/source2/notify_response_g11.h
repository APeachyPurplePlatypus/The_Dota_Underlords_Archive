#pragma once
// src: RTTI (.?AVCNotifyManager@@ in server.dll & client.dll);
//      disasm server.dll:0x3f4d10 / client.dll:0x2b5920 (AddListener, 287 B / 6ch x 2 = 12 open rows),
//             server.dll:0x3f4eb0 / client.dll:0x2b5ac0 (NotifyEntityDestroyed, 232 B / 7ch x 2 = 14 open rows),
//             server.dll:0x3f5240 / client.dll:0x2b5e50 (ReportEvent, 138 B / 5ch x 2 = 10 open rows, exact-refs).
// Standalone Source 2 CNotifyManager header (reads frozen server_entities.h / client_entities.h / entity_common.h / tier1_containers.h read-only; zero shadow structs, zero ODR).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/server_entities.h"

class INotifyEventListener {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132();
    virtual void OnNotifyEvent(CBaseEntity* pEntity, int32_t nEvent, void* pData); // slot 133 (+0x428, server.dll)

    CUtlSymbolLarge m_iszPrivateVScripts; // +0x08
    CEntityIdentity* m_pEntity;           // +0x10
};

class INotifyClientEventListener {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130();
    virtual void OnNotifyEvent(C_BaseEntity* pEntity, int32_t nEvent, void* pData); // slot 131 (+0x418, client.dll)

    CUtlSymbolLarge m_iszPrivateVScripts; // +0x08
    CEntityIdentity* m_pEntity;           // +0x10
};

struct CNotifyEntry {
    INotifyEventListener* m_pListener; // +0x00
    void* m_pTarget;                   // +0x08
};
static_assert(sizeof(CNotifyEntry) == 0x10, "CNotifyEntry size");

struct CNotifyEntitySystemView {
    CUtlSymbolLarge* GetDestroyedInputName(CUtlSymbolLarge* pOut); // server:0xb26cd0 / client:0xa570e0
};
extern CNotifyEntitySystemView* g_pNotifyEntitySystem; // server:0x12538a0 / client:0x111b040
extern void DispatchNotifyEntityInput(
    CEntityIdentity* pTargetIdentity,
    const CUtlSymbolLarge& symInputName,
    void* pActivator,
    void* pCaller,
    CVariant* pVariant,
    int32_t nOutputID); // server:0xb14d20 / client:0xa45420

class CNotifyManager {
public:
    virtual ~CNotifyManager();
    uint8_t m_OpaqueHead[0x10]; // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque CNotifyManager prefix before m_Listeners (+0x18)
    CUtlVector<CNotifyEntry> m_Listeners; // +0x18..+0x30

    void AddListener(INotifyEventListener* pListener, CBaseEntity* pTarget);     // server:0x3f4d10 (287 B, 6ch)
    void AddListener(INotifyEventListener* pListener, C_BaseEntity* pTarget);    // client:0x2b5920 (287 B, 6ch)
    void NotifyEntityDestroyed(CBaseEntity* pEntity, void* pUnused);             // server:0x3f4eb0 (232 B, 7ch)
    void NotifyEntityDestroyed(C_BaseEntity* pEntity, void* pUnused);            // client:0x2b5ac0 (232 B, 7ch)
    void ReportEvent(CBaseEntity* pEntity, int32_t nEvent, void* pData);         // server:0x3f5240 (138 B, 5ch, exact-refs)
    void ReportEvent(C_BaseEntity* pEntity, int32_t nEvent, void* pData);        // client:0x2b5e50 (138 B, 5ch, exact-refs)
};
static_assert(offsetof(CNotifyManager, m_Listeners) == 0x18, "CNotifyManager::m_Listeners");
