#pragma once
// src: server.dll:0x1275ce0 (the server's lobby; CServerGCManagerState::m_pLobby in server_inline_job_gc_server.h). The
//      two shared objects are read through CProtoBufSharedObject::Obj (message at +0x08): CSODACLobby::match_mode
//      (0x1a8ecf), CSODACServerStaticLobby::members (0x2ae745) and bot_difficulty (0x1a8ed8).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/gcsdk_pbso_p18.h"
#include "../../../protos/gen/dac_gcmessages_common.pb.h"
#include "../../../protos/gen/dac_gcmessages_server.pb.h"

namespace GCSDK {
template <typename Message_t, int nTypeID>
class CProtoBufSharedObject : public CProtoBufSharedObjectBase {
public:
    virtual google::protobuf::Message* GetPObject() const; // slot 9
    const Message_t& Obj() const { return m_msgObject; }   // src: public SDK name

private:
    Message_t m_msgObject; // +0x08
};
} // namespace GCSDK

typedef GCSDK::CProtoBufSharedObject<CSODACLobby, 101> CDACLobby;                   // src: RTTI (type id 101)
typedef GCSDK::CProtoBufSharedObject<CSODACServerStaticLobby, 105> CDACStaticLobby; // guess: name; RTTI (type id 105)

// guess: class and member names; leading members only
struct CDACServerLobby {
    void* m_pReserved[6];                 // +0x00..+0x30 not read here
    const CDACLobby* m_pLobby;            // +0x30
    void* m_pReserved38[10];              // +0x38..+0x88 not read here
    const CDACStaticLobby* m_pStaticLobby; // +0x88
};
static_assert(offsetof(CDACServerLobby, m_pLobby) == 0x30, "CDACServerLobby::m_pLobby");
static_assert(offsetof(CDACServerLobby, m_pStaticLobby) == 0x88, "CDACServerLobby::m_pStaticLobby");

extern CDACServerLobby* g_pServerLobby; // src: server.dll:0x1275ce0
