// src: RTTI (.?AVCDAC_UI_Shop@@, .?AVCUI_Root@@, .?AVCPanel2D@panorama@@,
//            .?AVIUIPanelClient@panorama@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@)
//      in client.dll (build 552)
// client.dll:0x212910 (371 B) CDAC_UI_Shop::~CDAC_UI_Shop (compiled with /GL)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

namespace panorama {
class IUIPanelClient {
public:
    virtual ~IUIPanelClient();
};

class CPanel2D : public IUIPanelClient {
public:
    virtual ~CPanel2D();
};
} // namespace panorama

class CUI_Root : public panorama::CPanel2D {
public:
    virtual ~CUI_Root();
    uint8_t m_BaseState[0x18]; // +0x08..+0x1f // RULE-EXCEPTION: filler-member, opaque CUI_Root fields
};

class __declspec(novtable) IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class __declspec(novtable) CGameEventListener : public IGameEventListener2 {
public:
    virtual ~CGameEventListener() {}
};

struct ShopListenerList_t;
struct ShopListenerNode_t {
    ShopListenerNode_t* m_pNext; // +0x00
    ShopListenerNode_t* m_pPrev; // +0x08
    ShopListenerList_t* m_pList; // +0x10

    inline ~ShopListenerNode_t();
};

struct ShopListenerList_t {
    uint64_t m_nReserved00;      // +0x00
    ShopListenerNode_t* m_pHead; // +0x08
};

ShopListenerNode_t::~ShopListenerNode_t() {
    if (m_pList) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (m_pList->m_pHead == this) {
            ShopListenerNode_t* pNext = m_pNext;
            m_pList->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pList = nullptr;
    }
}

class CDAC_UI_Shop;
extern CDAC_UI_Shop* g_pDACShopPanel; // src: client.dll:0x1181790

class CDAC_UI_Shop : public CUI_Root, public CGameEventListener {
public:
    uint8_t m_State28[0x108];          // +0x28..+0x12f // RULE-EXCEPTION: filler-member, opaque shop panel fields
    CUtlVector<void*> m_vecItems0;     // +0x130..+0x147
    CUtlVector<void*> m_vecItems1;     // +0x148..+0x15f
    ShopListenerNode_t m_ListenerNode; // +0x160..+0x177

    virtual ~CDAC_UI_Shop();
};
static_assert(offsetof(CDAC_UI_Shop, m_vecItems0) == 0x130, "m_vecItems0");
static_assert(offsetof(CDAC_UI_Shop, m_vecItems1) == 0x148, "m_vecItems1");
static_assert(offsetof(CDAC_UI_Shop, m_ListenerNode) == 0x160, "m_ListenerNode");

CDAC_UI_Shop::~CDAC_UI_Shop() {
    g_pDACShopPanel = nullptr;
}
