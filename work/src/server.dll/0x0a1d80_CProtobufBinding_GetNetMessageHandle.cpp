// src: RTTI CProtobufBinding (CNetMessagePB<187, CClientMsg_ClientUIEvent, 14, 1, 1>)
// server.dll:0x0a1d80..0x0a1e03 (131 B, 3 CHAININFO chunks: 0x0a1d80/38B, 0x0a1da6/46B, 0x0a1dd4/47B)

struct NetMessageHandle_t {
    int m_Value;
    NetMessageHandle_t() : m_Value(-1) {}
    NetMessageHandle_t(int v) : m_Value(v) {}
};

struct INetworkMessages {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual int FindNetworkMessagePartial(const char* pszName, bool bUnknown) = 0; // +0x70
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual NetMessageHandle_t GetNetMessageHandle(int nId) = 0; // +0x88
};

extern INetworkMessages* g_pNetworkMessages;

struct IProtobufBinding {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual const char* GetName() = 0; // +0x18
    virtual NetMessageHandle_t GetNetMessageHandle() = 0;
};

template <int ID, class T, int G, int R, int U>
struct CNetMessagePB {
    struct CProtobufBinding : public IProtobufBinding {
        virtual NetMessageHandle_t GetNetMessageHandle() override;
    };
};

template <int ID, class T, int G, int R, int U>
NetMessageHandle_t CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::GetNetMessageHandle() {
    static int s_nMessageID = -1;
    if (!g_pNetworkMessages)
        return NetMessageHandle_t();
    if (s_nMessageID == -1) {
        s_nMessageID = g_pNetworkMessages->FindNetworkMessagePartial(GetName(), false);
        if (s_nMessageID == -1)
            return NetMessageHandle_t();
    }
    return g_pNetworkMessages->GetNetMessageHandle(s_nMessageID);
}

class CClientMsg_ClientUIEvent {};
template NetMessageHandle_t CNetMessagePB<187, CClientMsg_ClientUIEvent, 14, 1, 1>::CProtobufBinding::GetNetMessageHandle();
