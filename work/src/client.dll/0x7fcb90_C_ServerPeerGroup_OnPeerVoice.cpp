// game/client/c_peer2peer.cpp: the voice message of a peer
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_peer2peer.cpp" line 0x17b; public c_peer2peer_netmessages.proto CP2P_Voice
#include "source2/client_peer2peer.h"
#include "source2/client_voice_audio.h"
#include "source2/client_voice_status.h"
#include "c_peer2peer_netmessages.pb.h"

void C_ServerPeerGroup::OnPeerVoice(const CP2P_Voice& msg, const CPeerToPeerAddress& from, int, uint32_t* pHandlerFlags) {
    if (msg.broadcast_group() > 1)
        return;
    if ((*pHandlerFlags & CP2P_Voice::Played_Audio) || from.m_nUserType != 0)
        return;
    if (!g_VoiceStatus || g_VoiceStatus->m_BanMgr.GetPlayerBan(from.m_steamID.ConvertToUint64()))
        return;
    uint64_t steamID = from.m_steamID.ConvertToUint64();
    if (!steamID)
        return;

    VoiceFormat_t format;
    // volatile: the locking methods of CThreadFastMutex are volatile (tier0_fastmutex.h)
    CAutoLockT<volatile CThreadFastMutex> lock(m_Mutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_peer2peer.cpp", 0x17b);
    const ServerPeer_t* pPeer = FindPeer(from);
    if (pPeer && pPeer->m_bHearVoice && msg.has_audio()) {
        uint32_t nBytes;
        const char* pData = GetVoiceAudio(msg.audio(), &format, &nBytes);
        if (pData && nBytes) {
            *pHandlerFlags |= CP2P_Voice::Played_Audio;
            g_pSoundService->ProcessVoiceData(steamID, pPeer->m_nPlayerSlot + 1, &format, pData, nBytes, false, nullptr);
        }
    }
}
