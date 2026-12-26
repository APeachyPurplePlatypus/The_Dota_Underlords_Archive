#pragma once
// src: RTTI .?AVCUI_PageManager@@ (client.dll:0x93d7a0), str "PageManagerSelectedPrimaryTabChanged"
//      (event type client.dll:0x10c9bcc, MakeEvent client.dll:0x93cd50);
//      public Source 2 panorama panel client & tier1/utlrbtree.h (`CUtlRBTree::Insert(node, 0)`).
// Declarations for client_pagemanager_primarytab_rbtree.cpp (/GL LTCG unity group).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlstring.h"
#include "utlrbtree_insert_mode.h"

struct CUIEventTypePM {
    uint32_t m_nId;
};

namespace panorama {
class IUIPanelClient {
public:
    virtual ~IUIPanelClient() = default;
};

class IUIEvent {
public:
    virtual ~IUIEvent() = default; // slot 0
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual IUIEvent* Clone() = 0; // slot 6 (+0x30)
};

class IUIPanelPM {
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
    virtual const char* GetPrimaryTabName(); // slot 84 (+0x2a0)
};

class IUIEnginePM {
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
    virtual void v48(); virtual void v49();
    virtual void DispatchEvent(IUIEvent* pEvent);                  // slot 50 (+0x190)
    virtual void v51();
    virtual bool HasEventListeners(const CUIEventTypePM& evtType); // slot 52 (+0x1a0)
};
} // namespace panorama

extern panorama::IUIEnginePM* g_pUIEnginePM; // src: client.dll:0x1121670

class PageManagerSelectedPrimaryTabChanged {
public:
    static CUIEventTypePM s_EventType; // src: client.dll:0x10c9bcc
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x93cd50
};

template <typename EventT>
static inline void DispatchUIEvent1(panorama::IUIPanelClient* pTarget, const char* a0) {
    if (g_pUIEnginePM->HasEventListeners(EventT::s_EventType)) {
        panorama::IUIEnginePM* pEngine = g_pUIEnginePM;
        pEngine->DispatchEvent(EventT::MakeEvent(pTarget, a0));
    }
}

template <class T, class I, typename L>
class CUtlRBTreeHetPM : public CUtlRBTreeInsertable<T, I, L> {
public:
    typedef CUtlRBTreeInsertable<T, I, L> Base;
    using Base::InvalidIndex;
    using Base::Element;
    using Base::LeftChild;
    using Base::RightChild;
    using Base::m_LessFunc;
    using Base::m_Root;

    template <typename K>
    I FindKey(const K& search) const {
        I current = m_Root;
        while (current != InvalidIndex()) {
            if (m_LessFunc(search, Element(current)))
                current = LeftChild(current);
            else if (m_LessFunc(Element(current), search))
                current = RightChild(current);
            else
                break;
        }
        return current;
    }
};

struct CPageMgrHistoryHeader {
    int m_nCount;
    void* m_pEntries;
    int m_nAllocationCount;
    int m_nGrowSize;
    int m_nCurrent;
    bool m_bRestoring;
    int m_nNavigationLockDepth; // +0x48 on CUI_PageManager
    int m_nReserved;
};
static_assert(sizeof(CPageMgrHistoryHeader) == 0x28, "CPageMgrHistoryHeader size");

struct CPageMgrPanelFields {
    void* m_pPanel;
    void* m_pParent;
    void* m_pStyle;
    void* m_pReserved20;
};
static_assert(sizeof(CPageMgrPanelFields) == 0x20, "CPageMgrPanelFields size");

class CUI_PageManagerLtcg : public panorama::IUIPanelClient {
public:
    struct Node_t {
        CUtlString key;
        panorama::IUIEvent* elem;
        Node_t() {}
        Node_t(const CUtlString& k, panorama::IUIEvent* e) : key(k), elem(e) {}
    };
    class CKeyLess {
    public:
        bool (*m_LessFunc)(const CUtlString&, const CUtlString&);
        bool operator()(const Node_t& a, const Node_t& b) const { return m_LessFunc(a.key, b.key); }
        bool operator()(const CUtlString& a, const Node_t& b) const { return m_LessFunc(a, b.key); }
        bool operator()(const Node_t& a, const CUtlString& b) const { return m_LessFunc(a.key, b); }
    };
    typedef CUtlRBTreeHetPM<Node_t, uint16_t, CKeyLess> MapTree_t;

    void InsertOrReplaceTabEvent(const CUtlString& key, panorama::IUIEvent* pElem) {
        uint16_t idx = m_TabEvents.FindKey(key);
        if (idx != MapTree_t::InvalidIndex()) {
            m_TabEvents.Element(idx).elem = pElem;
        } else {
            Node_t node(key, pElem);
            m_TabEvents.Insert(node, 0);
        }
    }

    CPageMgrPanelFields m_PanelFields; // +0x08..+0x28
    CPageMgrHistoryHeader m_History;   // +0x28..+0x50
    MapTree_t m_PrimaryPages;          // +0x50..+0x78
    MapTree_t m_TabEvents;             // +0x78..+0xa0
    CUtlString m_strCurrent;           // +0xa0
    CUtlString m_strOverride;          // +0xa8

    void UpdatePrimaryTab(panorama::IUIPanelPM* pPage, panorama::IUIEvent* pEvent);
};
static_assert(offsetof(CUI_PageManagerLtcg, m_History) == 0x28, "m_History offset");
static_assert(offsetof(CUI_PageManagerLtcg, m_History) + offsetof(CPageMgrHistoryHeader, m_nNavigationLockDepth) == 0x48, "m_nNavigationLockDepth offset");
static_assert(offsetof(CUI_PageManagerLtcg, m_TabEvents) == 0x78, "m_TabEvents offset");
static_assert(offsetof(CUI_PageManagerLtcg, m_strCurrent) == 0xa0, "m_strCurrent offset");
static_assert(offsetof(CUI_PageManagerLtcg, m_strOverride) == 0xa8, "m_strOverride offset");
