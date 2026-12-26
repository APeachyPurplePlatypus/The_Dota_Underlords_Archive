// src: RTTI (.?AVCGameParticleManager@@, constructor client.dll:0x6e7750 registers this callback at +0x48 of hook node at 0x6e7881);
//      protobuf CUserMsg_ParticleManager (work/protos/gen/usermessages.pb.h, Clear at client.dll:0x5b1010, MergeFrom at 0x5b45c0).
// client.dll:0x6eb710 (84 B) - guess: CGameParticleManager::QueueParticleMessage (appends a copy of an incoming CUserMsg_ParticleManager).

#include <stddef.h>
#include <stdint.h>

#include "usermessages.pb.h"
#include "source2/gameeventlistener.h"
#include "source2/tier1/utlvector.h"

extern template int CUtlVector<CUserMsg_ParticleManager>::AddToTail(); // src: client.dll:0x6d5440

class CGameParticleManager : public CGameEventListener {
public:
    void QueueParticleMessage(const CUserMsg_ParticleManager& msg); // src: guess - client.dll:0x6eb710

    CUtlVector<void*> m_MessageHooks;                           // +0x10
    bool m_bMessageHooksActive;                                 // +0x28
    CUtlVector<CUserMsg_ParticleManager> m_PendingMessages;     // +0x30
};
static_assert(sizeof(CUserMsg_ParticleManager) == 0xc8, "CUserMsg_ParticleManager size");
static_assert(offsetof(CGameParticleManager, m_PendingMessages) == 0x30, "m_PendingMessages offset");

void CGameParticleManager::QueueParticleMessage(const CUserMsg_ParticleManager& msg) {
    CUserMsg_ParticleManager& dst = m_PendingMessages[m_PendingMessages.AddToTail()];
    if (&msg != &dst) {
        dst.CUserMsg_ParticleManager::Clear();
        dst.MergeFrom(msg);
    }
}
