// src: schema CDAC_GM_Duos; str "CKV3TransferValHelper<enum EDACLobbyTeam,void>::SaveValue" @ 0xc99328;
//      server.dll:0x22f0b0..0x22f26e (446 B, 3 CHAININFO chunks),
//      KV3Save_Map<CUtlPair<EDACLobbyTeam, EDACLobbyTeam>, EDACLobbyTeam>.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gcmessages_common.pb.cc"
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save_dac.h"
#include "source2/kv3_transfer_save_proto_enum.h"

template <class T1, class T2>
void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlPair<T1, T2>& pair);

template <class K, class T>
void KV3Save_HashMap(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlHashMapLarge<K, T>& map) {
    pValue->SetArrayLength(map.Count(), 1);
    int nPair = 0;
    for (int i = 0; i < map.MaxElement(); ++i) {
        if (!map.IsValidIndex(i))
            continue;
        KeyValues3* pPair = pValue->GetArrayElementChecked(nPair++);
        const K& key = map.Key(i);
        const T& element = map.Element(i);
        pPair->SetArrayLength(2, 1);
        KeyValues3* pKeyElem = pPair->GetArrayElementChecked(0);
        KV3Save_Value(pContext, pKeyElem, key);
        KeyValues3* pValElem = pPair->GetArrayElementChecked(1);
        KV3Save_Value(pContext, pValElem, element);
    }
}

typedef CUtlPair<EDACLobbyTeam, EDACLobbyTeam> TeamPair_t;
template void KV3Save_HashMap<TeamPair_t, EDACLobbyTeam>(
    CKV3TransferSaveContext*, KeyValues3*, const CUtlHashMapLarge<TeamPair_t, EDACLobbyTeam>&);
