// src: work/include/source2/tier1/kv3.h (KeyValues3, CKV3MemberName, V_atofloat64);
//      work/include/source2/kv3_transfer_load_context.h (CKV3TransferLoadContext);
//      work/include/source2/dac_game_manager.h (IDACGameManager::FindUnitDefinition, g_pDACGameManager at server.dll:0x1253d90).
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/dac_game_manager.h"
#include "source2/kv3_transfer_load_context.h"
#include "source2/tier1/kv3.h"

static int32_t KV3GetInt(const KeyValues3* pVal, int32_t nDefault = 0) {
    uint8_t type = pVal->GetType();
    if (type == 2) {
        return pVal->m_bValue;
    } else if (type == 3) {
        return static_cast<int32_t>(pVal->m_nInt64);
    } else if (type == 4) {
        return static_cast<int32_t>(pVal->m_nInt64);
    } else if (type == 5) {
        return static_cast<int32_t>(pVal->m_flDouble);
    } else if (type == 6) {
        return static_cast<int32_t>(V_atofloat64(pVal->GetString("")));
    }
    return nDefault;
}

// src: guess - CKV3TransferLoadContext typed member loader for const DACUnitDef* (server.dll:0x0c0910, 281 B)
void LoadKV3UnitDefMember(
    CKV3TransferLoadContext* pContext,
    CKV3MemberName memberName,
    const DACUnitDef** ppOut,
    int32_t* pIndex) {
    KeyValues3* pRoot = reinterpret_cast<KeyValues3*>(pContext->m_pRoot);
    KeyValues3* pMember = pRoot->FindMember(CKV3MemberName(memberName.m_nHash, memberName.m_pszName), pIndex);
    if (pMember) {
        *ppOut = g_pDACGameManager->FindUnitDefinition(KV3GetInt(pMember, 0));
    } else {
        KeyValues3 defaultVal(static_cast<uint8_t>(1));
        *ppOut = g_pDACGameManager->FindUnitDefinition(KV3GetInt(&defaultVal, 0));
    }
}
