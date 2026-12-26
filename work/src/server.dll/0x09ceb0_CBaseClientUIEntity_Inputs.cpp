// src: data description of CBaseClientUIEntity (server.dll:0x09c270: inputs "Enable" / "Disable"); schema
//      (CBaseClientUIEntity::m_bEnabled +0x638). The handlers that follow are empty here and overridden by the derived classes
//      (RTTI vtables, slots 216 / 217).
#define GAME_DLL
#include "source2/networkvar.h"

struct inputdata_t;

class CBaseClientUIEntity {
public:
    typedef CBaseClientUIEntity ThisClass;

    virtual void EntSlot0(); virtual void EntSlot1(); virtual void EntSlot2(); virtual void EntSlot3(); virtual void EntSlot4();
    virtual void EntSlot5(); virtual void EntSlot6(); virtual void EntSlot7(); virtual void EntSlot8(); virtual void EntSlot9();
    virtual void EntSlot10(); virtual void EntSlot11(); virtual void EntSlot12(); virtual void EntSlot13(); virtual void EntSlot14();
    virtual void EntSlot15(); virtual void EntSlot16(); virtual void EntSlot17(); virtual void EntSlot18(); virtual void EntSlot19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex); // slot 20 (+0xa0)
    virtual void EntSlot21(); virtual void EntSlot22(); virtual void EntSlot23(); virtual void EntSlot24(); virtual void EntSlot25();
    virtual void EntSlot26(); virtual void EntSlot27(); virtual void EntSlot28(); virtual void EntSlot29(); virtual void EntSlot30();
    virtual void EntSlot31(); virtual void EntSlot32(); virtual void EntSlot33(); virtual void EntSlot34(); virtual void EntSlot35();
    virtual void EntSlot36(); virtual void EntSlot37(); virtual void EntSlot38(); virtual void EntSlot39(); virtual void EntSlot40();
    virtual void EntSlot41(); virtual void EntSlot42(); virtual void EntSlot43(); virtual void EntSlot44(); virtual void EntSlot45();
    virtual void EntSlot46(); virtual void EntSlot47(); virtual void EntSlot48(); virtual void EntSlot49(); virtual void EntSlot50();
    virtual void EntSlot51(); virtual void EntSlot52(); virtual void EntSlot53(); virtual void EntSlot54(); virtual void EntSlot55();
    virtual void EntSlot56(); virtual void EntSlot57(); virtual void EntSlot58(); virtual void EntSlot59(); virtual void EntSlot60();
    virtual void EntSlot61(); virtual void EntSlot62(); virtual void EntSlot63(); virtual void EntSlot64(); virtual void EntSlot65();
    virtual void EntSlot66(); virtual void EntSlot67(); virtual void EntSlot68(); virtual void EntSlot69(); virtual void EntSlot70();
    virtual void EntSlot71(); virtual void EntSlot72(); virtual void EntSlot73(); virtual void EntSlot74(); virtual void EntSlot75();
    virtual void EntSlot76(); virtual void EntSlot77(); virtual void EntSlot78(); virtual void EntSlot79(); virtual void EntSlot80();
    virtual void EntSlot81(); virtual void EntSlot82(); virtual void EntSlot83(); virtual void EntSlot84(); virtual void EntSlot85();
    virtual void EntSlot86(); virtual void EntSlot87(); virtual void EntSlot88(); virtual void EntSlot89(); virtual void EntSlot90();
    virtual void EntSlot91(); virtual void EntSlot92(); virtual void EntSlot93(); virtual void EntSlot94(); virtual void EntSlot95();
    virtual void EntSlot96(); virtual void EntSlot97(); virtual void EntSlot98(); virtual void EntSlot99(); virtual void EntSlot100();
    virtual void EntSlot101(); virtual void EntSlot102(); virtual void EntSlot103(); virtual void EntSlot104(); virtual void EntSlot105();
    virtual void EntSlot106(); virtual void EntSlot107(); virtual void EntSlot108(); virtual void EntSlot109(); virtual void EntSlot110();
    virtual void EntSlot111(); virtual void EntSlot112(); virtual void EntSlot113(); virtual void EntSlot114(); virtual void EntSlot115();
    virtual void EntSlot116(); virtual void EntSlot117(); virtual void EntSlot118(); virtual void EntSlot119(); virtual void EntSlot120();
    virtual void EntSlot121(); virtual void EntSlot122(); virtual void EntSlot123(); virtual void EntSlot124(); virtual void EntSlot125();
    virtual void EntSlot126(); virtual void EntSlot127(); virtual void EntSlot128(); virtual void EntSlot129(); virtual void EntSlot130();
    virtual void EntSlot131(); virtual void EntSlot132(); virtual void EntSlot133(); virtual void EntSlot134(); virtual void EntSlot135();
    virtual void EntSlot136(); virtual void EntSlot137(); virtual void EntSlot138(); virtual void EntSlot139(); virtual void EntSlot140();
    virtual void EntSlot141(); virtual void EntSlot142(); virtual void EntSlot143(); virtual void EntSlot144(); virtual void EntSlot145();
    virtual void EntSlot146(); virtual void EntSlot147(); virtual void EntSlot148(); virtual void EntSlot149(); virtual void EntSlot150();
    virtual void EntSlot151(); virtual void EntSlot152(); virtual void EntSlot153(); virtual void EntSlot154(); virtual void EntSlot155();
    virtual void EntSlot156(); virtual void EntSlot157(); virtual void EntSlot158(); virtual void EntSlot159(); virtual void EntSlot160();
    virtual void EntSlot161(); virtual void EntSlot162(); virtual void EntSlot163(); virtual void EntSlot164(); virtual void EntSlot165();
    virtual void EntSlot166(); virtual void EntSlot167(); virtual void EntSlot168(); virtual void EntSlot169(); virtual void EntSlot170();
    virtual void EntSlot171(); virtual void EntSlot172(); virtual void EntSlot173(); virtual void EntSlot174(); virtual void EntSlot175();
    virtual void EntSlot176(); virtual void EntSlot177(); virtual void EntSlot178(); virtual void EntSlot179(); virtual void EntSlot180();
    virtual void EntSlot181(); virtual void EntSlot182(); virtual void EntSlot183(); virtual void EntSlot184(); virtual void EntSlot185();
    virtual void EntSlot186(); virtual void EntSlot187(); virtual void EntSlot188(); virtual void EntSlot189(); virtual void EntSlot190();
    virtual void EntSlot191(); virtual void EntSlot192(); virtual void EntSlot193(); virtual void EntSlot194(); virtual void EntSlot195();
    virtual void EntSlot196(); virtual void EntSlot197(); virtual void EntSlot198(); virtual void EntSlot199(); virtual void EntSlot200();
    virtual void EntSlot201(); virtual void EntSlot202(); virtual void EntSlot203(); virtual void EntSlot204(); virtual void EntSlot205();
    virtual void EntSlot206(); virtual void EntSlot207(); virtual void EntSlot208(); virtual void EntSlot209(); virtual void EntSlot210();
    virtual void EntSlot211(); virtual void EntSlot212(); virtual void EntSlot213(); virtual void EntSlot214(); virtual void EntSlot215();
    virtual void OnEnabled(inputdata_t& inputdata);  // slot 216 (+0x6c0) guess: name
    virtual void OnDisabled(inputdata_t& inputdata); // slot 217 (+0x6c8) guess: name

    void InputEnable(inputdata_t& inputdata);
    void InputDisable(inputdata_t& inputdata);

    uint8_t m_Opaque08[0x638 - sizeof(void*)]; // RULE-EXCEPTION: filler-member, base class state not used here
    CNetworkVar(bool, m_bEnabled);             // +0x638
};
static_assert(offsetof(CBaseClientUIEntity, m_bEnabled) == 0x638, "CBaseClientUIEntity::m_bEnabled");

// server.dll:0x09ceb0
void CBaseClientUIEntity::InputEnable(inputdata_t& inputdata) {
    m_bEnabled = true;
    OnEnabled(inputdata);
}

// server.dll:0x09cf10
void CBaseClientUIEntity::InputDisable(inputdata_t& inputdata) {
    m_bEnabled = false;
    OnDisabled(inputdata);
}
