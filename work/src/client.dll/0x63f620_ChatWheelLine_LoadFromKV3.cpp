// src: disasm and strings; client.dll:0x63f620 (ChatWheelLine_t::LoadFromKV3, 765 B;
//      str "loc_token", "wheel_loc_token", "dev_operation", "underlord", "phase", "combat",
//      "Encountered an empty or missing localization token", "Localization tokens must begin with # - Found %s",
//      "Unable to find localization token '%s'", "slot", "priority", "item_def", "board_spray_slot")

#include "source2/client_dac_chat_wheel.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuilocalization.h"
#include "source2/tier1/kv3.h"

bool ChatWheelLine_t::LoadFromKV3(const KeyValues3* pKV, CUtlString* pError) {
    m_sText = pKV->GetMemberStringRaw(CKV3MemberName(0x1c06b170u, "loc_token"), "");
    m_sWheelLocToken = pKV->GetMemberStringRaw(CKV3MemberName(0x3aa1ba2cu, "wheel_loc_token"), "");
    m_sDevOperation = pKV->GetMemberStringRaw(CKV3MemberName(0x753c64e4u, "dev_operation"), "");
    m_sUnderlord = pKV->GetMemberStringRaw(CKV3MemberName(0x54024ffeu, "underlord"), "");
    m_sPhase = pKV->GetMemberStringRaw(CKV3MemberName(0x4d962115u, "phase"), "");

    m_ePhase = (V_stricmp_fast(m_sPhase.Get(), "combat") == 0) ? 2 : 0;

    auto ValidateLocToken = [&](const CUtlString& sToken, bool bRequired) -> bool {
        if (sToken.IsEmpty()) {
            if (bRequired) {
                *pError = "Encountered an empty or missing localization token";
                return false;
            }
            return true;
        }
        const char* pszToken = sToken.Get();
        if (pszToken[0] != '#') {
            pError->Format("Localization tokens must begin with # - Found %s", pszToken);
            return false;
        }
        if (!g_pUIEngine->UILocalize()->FindToken(pszToken)) {
            pError->Format("Unable to find localization token '%s'", pszToken);
            return false;
        }
        return true;
    };
    if (!ValidateLocToken(m_sText, true)) {
        return false;
    }
    if (!ValidateLocToken(m_sWheelLocToken, false)) {
        return false;
    }

    int nSlot = pKV->GetMemberInt(CKV3MemberName(0x80ba03d5u, "slot"), -1);
    if (nSlot < 0 || static_cast<uint32_t>(nSlot) >= 13u) {
        pError->Format("Encountered invalid slot (may have been missing slot specifier): %d", nSlot);
        return false;
    }
    m_nSlot = nSlot;
    m_nPriority = static_cast<uint32_t>(pKV->GetMemberUInt64(CKV3MemberName(0x33631172u, "priority"), 0));
    m_nItemDef = static_cast<uint32_t>(pKV->GetMemberUInt64(CKV3MemberName(0x6fe1780au, "item_def"), 0));
    m_nBoardSpraySlot = static_cast<uint32_t>(pKV->GetMemberUInt64(CKV3MemberName(0x330779dbu, "board_spray_slot"), 0));
    return true;
}
