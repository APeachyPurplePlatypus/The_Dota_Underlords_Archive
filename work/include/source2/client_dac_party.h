#pragma once
// src: RTTI .?AVCDACParty@@, .?AV?$CProtoBufSharedObject@VCSODACParty@@$0GI@@GCSDK@@ (client.dll): the shared object of the
//      party the local player is in. The message follows the vtable pointer: the party panel reads its party_id at +0x90 and
//      join_code at +0xa0 (client.dll:0x1a7f50, 0x1a7bd0), CSODACParty has them at +0x88 and +0x98.
#include <stddef.h>
#include <stdint.h>

#include "dac_gcmessages_common.pb.h"
#include "source2/gcsdk_pbso_p18.h"

namespace GCSDK {

// src: public SDK gcsdk/protobufsharedobject.h
template <typename Message_t, int nTypeID>
class CProtoBufSharedObject : public CProtoBufSharedObjectBase {
public:
    ~CProtoBufSharedObject() override {}
    int GetTypeID() const override { return nTypeID; }
    google::protobuf::Message* GetPObject() const override { return const_cast<Message_t*>(&m_msgObject); }
    const Message_t& Obj() const { return m_msgObject; }

private:
    Message_t m_msgObject; // +0x08
};

} // namespace GCSDK

const int k_EDACParty_SOTypeID = 0x68; // src: template argument in the RTTI name; guess: name

class CDACParty : public GCSDK::CProtoBufSharedObject<CSODACParty, k_EDACParty_SOTypeID> {
public:
    // src: guess - client.dll:0x6c3c90 checks compatibility and team assignments before matchmaking.
    int CheckMatchmaking(EDACMatchMode matchMode, EDACGameMode gameMode, unsigned flags,
                         uint32_t clientVersion, bool checkVersion, unsigned* botsNeeded) const;
    void Dump() const override; // slot 6: client.dll:0x6c39c0
};

extern CDACParty* g_pDACParty; // src: client.dll:0x11574b8; guess: name (the party the local player is in)
