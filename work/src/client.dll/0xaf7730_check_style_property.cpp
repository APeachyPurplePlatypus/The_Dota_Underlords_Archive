// src: guess - check style property list or value for matching key (client.dll:0xaf7730, 282 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)

#include <stdint.h>

namespace panorama {

struct StyleSymbolByte {
    uint8_t m_nId;
    StyleSymbolByte(const StyleSymbolByte& other) : m_nId(other.m_nId) {}
};

struct StylePropEntry {
    char m_Reserved00[0x48];
    const void* m_pKey; // +0x48
};

struct StylePropVec {
    int32_t m_nCount;          // +0x00
    StylePropEntry** m_pItems; // +0x08
};

class IStyleQuery {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual bool HasProperty(StyleSymbolByte sym) = 0;                          // +0x10
    virtual void Slot3() = 0; virtual void Slot4() = 0; virtual void Slot5() = 0;
    virtual void Slot6() = 0; virtual void Slot7() = 0; virtual void Slot8() = 0;
    virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
    virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0;
    virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0;
    virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void GetPropertyValue(const void** ppKey, float* pflValue) = 0;     // +0x140
    virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0;
    virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0;
    virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0;
    virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0;
    virtual void Slot59() = 0; virtual void Slot60() = 0; virtual void Slot61() = 0;
    virtual void Slot62() = 0; virtual void Slot63() = 0; virtual void Slot64() = 0;
    virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0;
    virtual void Slot71() = 0; virtual void Slot72() = 0; virtual void Slot73() = 0;
    virtual void Slot74() = 0; virtual void Slot75() = 0; virtual void Slot76() = 0;
    virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0;
    virtual void Slot83() = 0; virtual void Slot84() = 0; virtual void Slot85() = 0;
    virtual void Slot86() = 0; virtual void Slot87() = 0; virtual void Slot88() = 0;
    virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0;
    virtual void Slot95() = 0; virtual void Slot96() = 0;
    virtual const StylePropVec* GetPropertyList() = 0;                          // +0x308
};

class IUIPanelStyleHost {
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual bool ShouldDrawChildren(void* pChild) = 0; // +0x200
    virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual IStyleQuery* AccessIUIStyle() = 0;         // +0x220
};

extern StyleSymbolByte g_symStylePropA; // src: guess - client.dll:0x1122b0a
extern StyleSymbolByte g_symStylePropB; // src: guess - client.dll:0x1122ba3

class CPanelStyleChecker {
public:
    void* m_pVTable;             // +0x00
    IUIPanelStyleHost* m_pPanel; // +0x08

    bool CheckStyleProperty(void* pUnused, const void* pTarget); // src: guess - client.dll:0xaf7730
};

bool CPanelStyleChecker::CheckStyleProperty(void* pUnused, const void* pTarget) {
    if (m_pPanel->AccessIUIStyle()->HasProperty(g_symStylePropA)) {
        const StylePropVec* pList = m_pPanel->AccessIUIStyle()->GetPropertyList();
        if (pList) {
            for (int i = 0; i < pList->m_nCount; ++i) {
                if (pList->m_pItems[i]->m_pKey == pTarget) {
                    m_pPanel->ShouldDrawChildren(nullptr);
                    return true;
                }
            }
        }
        return true;
    }

    if (m_pPanel->AccessIUIStyle()->HasProperty(g_symStylePropB)) {
        const void* pKey = nullptr;
        float flVal = 0.0f;
        m_pPanel->AccessIUIStyle()->GetPropertyValue(&pKey, &flVal);
        if (pKey == pTarget) {
            m_pPanel->ShouldDrawChildren(nullptr);
            return true;
        }
    }

    return false;
}

} // namespace panorama
