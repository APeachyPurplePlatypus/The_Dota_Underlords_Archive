// src: RTTI (CGameMsg_k_EMsgClientToServerLoadShareCode, server.dll:0x1d4330..0x1d4402, 210 B, 3 CHAININFO chunks);
//      guess - HandleMessage method name, DecodeShareCode / ApplyShareCode / GetOpponentPlayer names.

#include <stdint.h>
#include <string>

#include "source2/dac_share_code.h"
#include "source2/server_dac_gamerules_w20.h"
#include "dac_gamemessages.pb.h"

bool DecodeShareCode(DACShareCode_t* pOut, const std::string& strShareCode);                              // src: server.dll:0x322c00
void ApplyShareCode(CDACPlayerState* pPlayer, CDACPlayerState* pOpponent, const DACShareCode_t* pCode);  // src: server.dll:0x324080

// Vtable view for CDACGameMode slot 37 (+0x128), which is untyped (Unk_37) in the frozen shared header.
class IDACGameModeOpponentLookup {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual CDACPlayerState* GetOpponentPlayer(CDACPlayerState* pPlayer) = 0; // slot 37 (+0x128)
};

class CGameMsg_k_EMsgClientToServerLoadShareCode {
public:
    virtual ~CGameMsg_k_EMsgClientToServerLoadShareCode() = default;
    virtual void HandleMessage(uint32_t unAccountID, const CMsgClientToServerLoadShareCode& msg); // src: server.dll:0x1d4330
};

void CGameMsg_k_EMsgClientToServerLoadShareCode::HandleMessage(uint32_t unAccountID, const CMsgClientToServerLoadShareCode& msg)
{
    CDACGameMode* pGameMode = g_pDACGameRules->m_pGameMode;
    if (!pGameMode || pGameMode->GetGameMode() != 5)
        return;

    CDACPlayerState* pPlayer = nullptr;
    for (CDACPlayerState* pCandidate : g_pDACGameRules->m_vecPlayerStates) {
        if (pCandidate->m_unAccountID == unAccountID) {
            ++pCandidate->m_nChangeNumber;
            pPlayer = pCandidate;
            break;
        }
    }
    if (!pPlayer)
        return;

    DACShareCode_t shareCode;
    if (!DecodeShareCode(&shareCode, msg.share_code()))
        return;

    CDACPlayerState* pOpponent =
        reinterpret_cast<IDACGameModeOpponentLookup*>(g_pDACGameRules->m_pGameMode)->GetOpponentPlayer(pPlayer);
    ApplyShareCode(pPlayer, pOpponent, &shareCode);
}
