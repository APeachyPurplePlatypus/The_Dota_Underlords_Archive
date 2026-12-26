#pragma once
// src: RTTI (.?AVCAnimGraphTraceFilter@@) + schema (CGameSceneNode::m_pOwner +0x40, m_pParent +0x48;
//      server.dll CBaseEntity::m_pGameSceneNode +0x1a0, m_bIsNPC +0x20a;
//      client.dll C_BaseEntity::m_pGameSceneNode +0x288, m_bIsNPC +0x4c9).
//      server.dll:0x3e6710 (114 B) / client.dll:0x2a9420 (113 B) (ShouldHitEntity, zero /d2).

#include <stddef.h>
#include <stdint.h>

class CAnimGraphTraceEnt;

struct AnimGraphTraceNode {
    uint8_t m_NodePrefix[0x40]; // +0x00..+0x40 // RULE-EXCEPTION: filler-member, opaque CGameSceneNode prefix
    CAnimGraphTraceEnt* m_pOwner;  // +0x40 (schema: CGameSceneNode::m_pOwner)
    AnimGraphTraceNode* m_pParent; // +0x48 (schema: CGameSceneNode::m_pParent)
};
static_assert(offsetof(AnimGraphTraceNode, m_pOwner) == 0x40, "AnimGraphTraceNode::m_pOwner");
static_assert(offsetof(AnimGraphTraceNode, m_pParent) == 0x48, "AnimGraphTraceNode::m_pParent");

class CAnimGraphTraceEnt {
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
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146();
#ifdef CLIENT_DLL
    virtual void v147();
    virtual bool IsIgnoredB(); // client slot 148 (+0x4a0)
    virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152();
    virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156();
    virtual void v157(); virtual void v158();
    virtual bool IsIgnoredA(); // client slot 159 (+0x4f8)
    uint8_t m_EntPrefix[0x280];        // +0x008..+0x288 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity prefix
    AnimGraphTraceNode* m_pGameSceneNode; // +0x288 (schema: C_BaseEntity::m_pGameSceneNode)
    uint8_t m_EntMid[0x239];           // +0x290..+0x4c9 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity mid fields
    uint8_t m_bIsNPC;                  // +0x4c9 (schema: C_BaseEntity::m_bIsNPC)
#else
    virtual bool IsIgnoredB(); // server slot 147 (+0x498)
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160();
    virtual void* IsIgnoredA(); // server slot 161 (+0x508)
    uint8_t m_EntPrefix[0x198];        // +0x008..+0x1a0 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
    AnimGraphTraceNode* m_pGameSceneNode; // +0x1a0 (schema: CBaseEntity::m_pGameSceneNode)
    uint8_t m_EntMid[0x62];            // +0x1a8..+0x20a // RULE-EXCEPTION: filler-member, opaque CBaseEntity mid fields
    uint8_t m_bIsNPC;                  // +0x20a (schema: CBaseEntity::m_bIsNPC)
#endif
};
#ifdef CLIENT_DLL
static_assert(offsetof(CAnimGraphTraceEnt, m_pGameSceneNode) == 0x288, "C_BaseEntity::m_pGameSceneNode");
static_assert(offsetof(CAnimGraphTraceEnt, m_bIsNPC) == 0x4c9, "C_BaseEntity::m_bIsNPC");
#else
static_assert(offsetof(CAnimGraphTraceEnt, m_pGameSceneNode) == 0x1a0, "CBaseEntity::m_pGameSceneNode");
static_assert(offsetof(CAnimGraphTraceEnt, m_bIsNPC) == 0x20a, "CBaseEntity::m_bIsNPC");
#endif

class CAnimGraphTraceBase {
public:
    virtual bool ShouldHitEntity(CAnimGraphTraceEnt* pEnt);
};

class CAnimGraphTraceFilter : public CAnimGraphTraceBase {
public:
    virtual bool ShouldHitEntity(CAnimGraphTraceEnt* pEnt) override;
};
