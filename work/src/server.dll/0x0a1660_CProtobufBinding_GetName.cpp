// src: RTTI (`CNetMessagePB<282, CClientMsg_ClientUIEvent, ...>::CProtobufBinding::GetName`,
//            server.dll @ 0x0a1660, 912 B)
// Reconstructed from extracted `work/protos/clientmessages.proto` (`work/protos/gen/clientmessages.pb.h`).

#include <stddef.h>
#include <stdint.h>
#include <string>
#include "clientmessages.pb.h"

__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

namespace protobuf_clientmessages_2eproto {

void InitDefaultsCClientMsg_ClientUIEventImpl();

inline void InitDefaultsCClientMsg_ClientUIEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCClientMsg_ClientUIEventImpl);
}

}  // namespace protobuf_clientmessages_2eproto

inline CClientMsg_ClientUIEvent::CClientMsg_ClientUIEvent()
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL) {
    if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
        ::protobuf_clientmessages_2eproto::InitDefaultsCClientMsg_ClientUIEventInline();
    }
    SharedCtor();
}

inline void CClientMsg_ClientUIEvent::SharedCtor() {
    _cached_size_ = 0;
    data1_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    data2_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    ::memset(&event_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&client_ehandle_) -
        reinterpret_cast<char*>(&event_)) + sizeof(client_ehandle_));
}

class IProtobufBinding {
public:
    virtual const char* GetName() const = 0;
};

template <int MSG_ID, typename T>
class CProtobufBinding : public IProtobufBinding {
public:
    static std::string s_strName;

    const char* GetName() const override {
        if (s_strName.empty()) {
            T msg;
            char szID[32];
            V_snprintf(szID, sizeof(szID), "%d", MSG_ID);
            s_strName = msg.GetTypeName() + " [" + std::string(szID) + "]";
        }
        return s_strName.c_str();
    }
};

template <int MSG_ID, typename T>
std::string CProtobufBinding<MSG_ID, T>::s_strName;

CProtobufBinding<282, CClientMsg_ClientUIEvent> g_BindingClientUIEvent;
