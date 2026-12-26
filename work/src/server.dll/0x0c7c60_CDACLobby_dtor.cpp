// src: RTTI .?AV?$CProtoBufSharedObject@VCSODACLobby@@$0GF@@GCSDK@@
// server.dll 0x0c7c60, scalar deleting destructor (five unwind records).
#include "source2/gcsdk_pbso_p18.h"
#include "dac_gcmessages_common.pb.h"

// src: dac_gcmessages_common.proto, CSODACLobby owns only scalar fields
// and protobuf metadata. Member destruction performs all cleanup.
CSODACLobby::~CSODACLobby() = default;

namespace GCSDK {
template <typename Message_t, int nTypeID>
class CProtoBufSharedObject : public CProtoBufSharedObjectBase {
public:
    CProtoBufSharedObject() {}
    ~CProtoBufSharedObject() override {}
    int GetTypeID() const override { return nTypeID; }
    bool BParseFromMessage(CSOID owner, CUtlBuffer& buf) override;
    bool BUpdateFromNetwork(const CSharedObject& update) override;
    void Copy(const CSharedObject& other) override;
    google::protobuf::Message* GetPObject() const override;

private:
    Message_t m_msgObject;
};

template CProtoBufSharedObject<CSODACLobby, 101>::CProtoBufSharedObject();
static_assert(sizeof(CProtoBufSharedObject<CSODACLobby, 101>) == 0x58, "Lobby allocation size");
} // namespace GCSDK
