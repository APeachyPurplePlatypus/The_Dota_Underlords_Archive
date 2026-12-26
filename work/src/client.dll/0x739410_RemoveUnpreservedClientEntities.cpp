// src: RTTI .?AVCGameEntitySystem@@ (client.dll:0x111b040); client.dll:0x739410 (106 B);
//      callee client.dll:0xa593c0 (CGameEntitySystem::RemoveEntity).
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

class C_BaseEntity;

class C_BaseEntityPreserveVtbl {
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
    virtual bool ShouldPreserve(); // slot 148 (+0x4a0)
};

struct EntityListNode_t {
    C_BaseEntityPreserveVtbl* m_pInstance; // +0x00
    void* m_pClass;                        // +0x08
    uint32_t m_EHandle;                    // +0x10
    uint32_t m_aLinks[17];                 // +0x14..+0x57 // RULE-EXCEPTION: filler-member, opaque CEntityIdentity link metadata
    EntityListNode_t* m_pNext;             // +0x58

    int GetEntryIndex() const {
        if (m_EHandle == 0xFFFFFFFFu)
            return 0x7FFF;
        return static_cast<int>(m_EHandle & 0x7FFFu);
    }
};
static_assert(offsetof(EntityListNode_t, m_EHandle) == 0x10, "m_EHandle");
static_assert(offsetof(EntityListNode_t, m_pNext) == 0x58, "m_pNext");

class CGameEntitySystemView {
public:
    void RemoveEntity(EntityListNode_t* pIdentity); // client.dll:0xa593c0

    uint64_t m_aPrefix[0x43];          // +0x000..+0x217 // RULE-EXCEPTION: filler-member, opaque CGameEntitySystem prefix
    EntityListNode_t* m_pFirstEntity;  // +0x218
};
static_assert(offsetof(CGameEntitySystemView, m_pFirstEntity) == 0x218, "m_pFirstEntity");

extern CGameEntitySystemView* g_pGameEntitySystemView; // client.dll:0x111b040

// src: guess - remove non-preserved client-side entities (entry index >= 0x4000) from CGameEntitySystem (client.dll:0x739410)
void RemoveUnpreservedClientEntities() {
    for (EntityListNode_t* pEnt = g_pGameEntitySystemView->m_pFirstEntity; pEnt != nullptr; pEnt = pEnt->m_pNext) {
        if (pEnt->GetEntryIndex() >= 0x4000 && !pEnt->m_pInstance->ShouldPreserve()) {
            g_pGameEntitySystemView->RemoveEntity(pEnt);
        }
    }
}
