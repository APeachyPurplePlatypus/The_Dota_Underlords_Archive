// src: client.dll:0x6b1c60 (70 B)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

class IArrayFillHost {
public:
    virtual int GetFillValue() = 0; // slot 165 (+0x528)
};

class CArrayFillObject {
public:
    virtual void* Slot0(); virtual void* Slot1(); virtual void* Slot2(); virtual void* Slot3();
    virtual void* Slot4(); virtual void* Slot5(); virtual void* Slot6(); virtual void* Slot7();
    virtual void* Slot8(); virtual void* Slot9(); virtual void* Slot10(); virtual void* Slot11();
    virtual void* Slot12(); virtual void* Slot13(); virtual void* Slot14(); virtual void* Slot15();
    virtual void* Slot16(); virtual void* Slot17(); virtual void* Slot18(); virtual void* Slot19();
    virtual void* Slot20(); virtual void* Slot21(); virtual void* Slot22(); virtual void* Slot23();
    virtual void* Slot24(); virtual void* Slot25(); virtual void* Slot26(); virtual void* Slot27();
    virtual void* Slot28(); virtual void* Slot29(); virtual void* Slot30(); virtual void* Slot31();
    virtual void* Slot32(); virtual void* Slot33(); virtual void* Slot34(); virtual void* Slot35();
    virtual void* Slot36(); virtual void* Slot37(); virtual void* Slot38(); virtual void* Slot39();
    virtual void* Slot40(); virtual void* Slot41(); virtual void* Slot42(); virtual void* Slot43();
    virtual void* Slot44(); virtual void* Slot45(); virtual void* Slot46(); virtual void* Slot47();
    virtual void* Slot48(); virtual void* Slot49(); virtual void* Slot50(); virtual void* Slot51();
    virtual void* Slot52(); virtual void* Slot53(); virtual void* Slot54(); virtual void* Slot55();
    virtual void* Slot56(); virtual void* Slot57(); virtual void* Slot58(); virtual void* Slot59();
    virtual void* Slot60(); virtual void* Slot61(); virtual void* Slot62(); virtual void* Slot63();
    virtual void* Slot64(); virtual void* Slot65(); virtual void* Slot66(); virtual void* Slot67();
    virtual void* Slot68(); virtual void* Slot69(); virtual void* Slot70(); virtual void* Slot71();
    virtual void* Slot72(); virtual void* Slot73(); virtual void* Slot74(); virtual void* Slot75();
    virtual void* Slot76(); virtual void* Slot77(); virtual void* Slot78(); virtual void* Slot79();
    virtual void* Slot80(); virtual void* Slot81(); virtual void* Slot82(); virtual void* Slot83();
    virtual void* Slot84(); virtual void* Slot85(); virtual void* Slot86(); virtual void* Slot87();
    virtual void* Slot88(); virtual void* Slot89(); virtual void* Slot90(); virtual void* Slot91();
    virtual void* Slot92(); virtual void* Slot93(); virtual void* Slot94(); virtual void* Slot95();
    virtual void* Slot96(); virtual void* Slot97(); virtual void* Slot98(); virtual void* Slot99();
    virtual void* Slot100(); virtual void* Slot101(); virtual void* Slot102(); virtual void* Slot103();
    virtual void* Slot104(); virtual void* Slot105(); virtual void* Slot106(); virtual void* Slot107();
    virtual void* Slot108(); virtual void* Slot109(); virtual void* Slot110(); virtual void* Slot111();
    virtual void* Slot112(); virtual void* Slot113(); virtual void* Slot114(); virtual void* Slot115();
    virtual void* Slot116(); virtual void* Slot117(); virtual void* Slot118(); virtual void* Slot119();
    virtual void* Slot120(); virtual void* Slot121(); virtual void* Slot122(); virtual void* Slot123();
    virtual void* Slot124(); virtual void* Slot125(); virtual void* Slot126(); virtual void* Slot127();
    virtual void* Slot128(); virtual void* Slot129(); virtual void* Slot130(); virtual void* Slot131();
    virtual void* Slot132(); virtual void* Slot133(); virtual void* Slot134(); virtual void* Slot135();
    virtual void* Slot136(); virtual void* Slot137(); virtual void* Slot138(); virtual void* Slot139();
    virtual void* Slot140(); virtual void* Slot141(); virtual void* Slot142(); virtual void* Slot143();
    virtual void* Slot144(); virtual void* Slot145(); virtual void* Slot146(); virtual void* Slot147();
    virtual void* Slot148(); virtual void* Slot149(); virtual void* Slot150(); virtual void* Slot151();
    virtual void* Slot152(); virtual void* Slot153(); virtual void* Slot154(); virtual void* Slot155();
    virtual void* Slot156(); virtual void* Slot157(); virtual void* Slot158(); virtual void* Slot159();
    virtual void* Slot160(); virtual void* Slot161(); virtual void* Slot162(); virtual void* Slot163();
    virtual void* Slot164();
    virtual int GetFillValue() = 0; // slot 165 (+0x528)

    uint8_t m_Prefix[0xd6c]; // +0x008..+0xd74 // RULE-EXCEPTION: filler-member, opaque object prefix
    int32_t m_nCount;        // +0xd74
    int32_t m_Values[1];     // +0xd78
};
static_assert(offsetof(CArrayFillObject, m_nCount) == 0xd74, "m_nCount offset");
static_assert(offsetof(CArrayFillObject, m_Values) == 0xd78, "m_Values offset");

// src: guess - fill m_Values[0..m_nCount-1] with virtual GetFillValue() result (client.dll:0x6b1c60)
void FillIntArrayFromVCall(void* pSelf, void* pArg1, CArrayFillObject** ppTarget) {
    CArrayFillObject* pTarget = *ppTarget;
    int nValue = pTarget->GetFillValue();
    for (int i = 0; i < pTarget->m_nCount; ++i) {
        pTarget->m_Values[i] = nValue;
    }
}
