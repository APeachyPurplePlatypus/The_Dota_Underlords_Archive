// src: RTTI (.?AVC_DAC_NPC_AnimState_PostCombat_Celebration@@ in client.dll:0x62cae0)
// Reconstructed C_DAC_NPC_AnimState_PostCombat_Celebration methods: OnEnter.

#include "../../include/source2/client_dac_npc_celebration.h"

static inline float GetCelebCurTime() {
    CCelebGlobalVars* pGlobals = g_pCelebGlobalVars;
    if (!pGlobals) {
        return 0.0f;
    }
    if (!pGlobals->m_bAccessChecked && !pGlobals->m_bInSimulation && pGlobals->m_pfnAccessCheck) {
        pGlobals->m_pfnAccessCheck(1);
    }
    return pGlobals->m_flCurTime;
}

class ICelebAliveEntity {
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
    virtual void v145(); virtual void v146();
    virtual bool IsAliveForCelebration(); // slot 147 (+0x498)
};

static inline void SetNpcFlatOrigin(ICelebDacNpcEntity* pNpc, const Vector& v) {
    Vector pos = v;
    pos.z = 0.0f;
    static_cast<ICelebSceneNode*>(static_cast<void*>(pNpc->m_pGameSceneNode))->SetAbsOrigin(pos);
}

void C_DAC_NPC_AnimState_PostCombat_Celebration::OnEnter() {
    m_bCelebrating =
        static_cast<ICelebAliveEntity*>(static_cast<void*>(m_pNpc))->IsAliveForCelebration()
        && !m_pNpc->m_bSuppressPostCombatCelebration;
    if (m_bCelebrating) {
        if (!m_pNpc->IsUnderlord()) {
            QAngle ang;
            ang.x = 0.0f;
            ang.y = -90.0f;
            ang.z = 0.0f;
            static_cast<ICelebSceneNode*>(static_cast<void*>(m_pNpc->m_pGameSceneNode))->SetAbsAngles(ang);
        }

        ICelebSceneNode* pNode = static_cast<ICelebSceneNode*>(static_cast<void*>(m_pNpc->m_pGameSceneNode));
        pNode->UpdateWorldSpace();
        SetNpcFlatOrigin(m_pNpc, pNode->m_vecAbsOrigin);

        HSequence hSeq = m_pNpc->SelectActivity(0x637);
        int32_t nSeq = hSeq.m_Value;
        if (nSeq == -1) {
            HSequence hFallback = m_pNpc->SelectActivity(0x5dc);
            hSeq = hFallback;
            nSeq = hSeq.m_Value;
        }

        CCelebSkeletonInstance* pSkel = static_cast<ICelebSceneNode*>(static_cast<void*>(m_pNpc->m_pGameSceneNode))->GetSkeletonInstance();
        ICelebAnimController* pCtrl = pSkel ? pSkel->m_pAnimCtrl : nullptr;
        pCtrl->ResetSequence(nSeq, false);

        if (!m_pNpc->IsUnderlord()) {
            void* hParticleDef = g_pCelebParticleMgr->GetParticleIndex("particles/ui/end_of_round/victory/eor_victory_hero.vpcf", m_pNpc);
            Vector offset = g_CelebZeroVec;
            Celeb_CreateParticle(m_pNpc->m_Particles, hParticleDef, 1, 0, 0, &offset, nullptr);
        }
    }

    m_flStartTime = GetCelebCurTime();
}
