// src: schema (embedded networked subobject at +0x550, int32_t +0x30/+0x580, bool +0x591), server.dll:0x707580 (82 B)
#include <cstdint>

#define GAME_DLL
#include "source2/networkvar.h"

class CNetworkedSubObj_707580
{
public:
    typedef CNetworkedSubObj_707580 ThisClass;

    virtual void Slot00();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex); // +0x08

    uint8_t m_aFields[0x30 - 0x08];
    CNetworkVar(int32_t, m_nCounter); // +0x30
};

class CSubObjResetEntity_707580
{
public:
    uint8_t m_aHead[0x550];
    CNetworkedSubObj_707580 m_SubObj; // +0x550 (m_nCounter @ +0x580)
    uint8_t m_aMid[0x591 - 0x588];
    bool m_bActive;                   // +0x591

    void ResetSubObjState();
};

void CSubObjResetEntity_707580::ResetSubObjState()
{
    m_SubObj.m_nCounter = 0;
    m_bActive = false;
}
