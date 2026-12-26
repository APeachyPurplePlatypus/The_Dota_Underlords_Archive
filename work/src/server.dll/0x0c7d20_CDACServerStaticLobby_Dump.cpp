// src: RTTI .?AVCDACServerStaticLobby@@ : .?AV?$CProtoBufSharedObject@VCSODACServerStaticLobby@@$0GJ@@GCSDK@@ (vtable
//      server.dll:0xde7578 slot 6); str "Message of type %u (key %llu) did not have a registered type for display\n"
#include "source2/gcsdk_pbso_p18.h"
#include "source2/gcsdk_util_p20.h" // CGCSpewGroup
#include "dac_gcmessages_server.pb.h"
#include "econ_gcmessages.pb.h"

namespace GCSDK {

template <typename Message_t, int nTypeID>
class CProtoBufSharedObject : public CProtoBufSharedObjectBase {
public:
    virtual google::protobuf::Message* GetPObject() const; // slot 9: server.dll:0x0c7dd0
    const Message_t& Obj() const { return m_msgObject; }   // src: public SDK name

private:
    Message_t m_msgObject; // +0x08
};

} // namespace GCSDK

extern GCSDK::CGCSpewGroup SPEW_CONSOLE; // src: public SDK name; server.dll:0x1118de8 (its text is "console")

class CDACServerStaticLobby : public GCSDK::CProtoBufSharedObject<CSODACServerStaticLobby, 105> {
public:
    virtual void Dump() const override;
};

// guess: name. Each entry prints one message type and returns false when the block is of another type.
typedef bool (*DumpExtraMsgBlockFn_t)(const CExtraMsgBlock& msgBlock);
extern const DumpExtraMsgBlockFn_t g_DumpExtraMsgBlockFns[3]; // src: server.dll:0xc9e888 (0x0c7df0, 0x0c8090, 0x0c8230)

void CDACServerStaticLobby::Dump() const {
    CProtoBufSharedObject::Dump();

    for (const CExtraMsgBlock& msgBlock : Obj().extra_messages()) {
        bool bRegistered = false;
        for (uint32_t i = 0; i < 3; ++i) {
            if (g_DumpExtraMsgBlockFns[i](msgBlock)) {
                bRegistered = true;
                break;
            }
        }
        if (!bRegistered) {
            SPEW_CONSOLE.EmitWarning("Message of type %u (key %llu) did not have a registered type for display\n", msgBlock.msg_type(), msgBlock.msg_key());
        }
    }
}
