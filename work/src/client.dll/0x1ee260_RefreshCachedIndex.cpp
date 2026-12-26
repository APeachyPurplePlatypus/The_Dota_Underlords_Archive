// src: guess - updates cached sequence/frame index from global system slot 75 (client.dll:0x1ee260, 75 B)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

struct GlobalState_IdxView {
    uint8_t m_Opaque00[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque prefix before m_nState
    int32_t m_nState;         // +0x58
};

class IIndexSource_View {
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
    virtual void v72(); virtual void v73(); virtual void v74();
    virtual int32_t GetCurrentIndex(); // slot 75 (+0x258)
};

extern GlobalState_IdxView* g_pGlobalIdxState;
extern IIndexSource_View* g_pIndexSource;

class CPanel_CachedIdxView {
public:
    uint8_t m_Opaque00[0x34]; // +0x00..+0x34 // RULE-EXCEPTION: filler-member, opaque prefix before m_nCachedIdx
    int32_t m_nCachedIdx;     // +0x34
    uint8_t m_Opaque38[0x4a]; // +0x38..+0x82 // RULE-EXCEPTION: filler-member, opaque prefix before m_bEnabled
    bool m_bEnabled;          // +0x82

    bool RefreshCachedIndex();
};
static_assert(offsetof(CPanel_CachedIdxView, m_nCachedIdx) == 0x34, "m_nCachedIdx offset");
static_assert(offsetof(CPanel_CachedIdxView, m_bEnabled) == 0x82, "m_bEnabled offset");

bool CPanel_CachedIdxView::RefreshCachedIndex() {
    if (g_pGlobalIdxState->m_nState == 0 && m_bEnabled) {
        m_nCachedIdx = g_pIndexSource->GetCurrentIndex() + 1;
    } else {
        m_nCachedIdx = -1;
    }
    return true;
}
