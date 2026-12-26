#pragma once
// src: RTTI (CNetMessagePB<ID, T, G, R, U>::CProtobufBinding across 98 server.dll + 107 client.dll vtables);
//      disasm server.dll:0x0a1d80..0x0a1e03 (131 B, 3 CHAININFO chunks).
// Reconstructed Source 2 protobuf network-message binding base and CNetMessagePB::CProtobufBinding template.

#include <string>

struct NetMessageHandle_t {
    int m_Value;
    NetMessageHandle_t() : m_Value(-1) {}
    NetMessageHandle_t(int v) : m_Value(v) {}
};

struct INetworkMessages {
    virtual void FindNetworkMessageByID() = 0;       // +0x00
    virtual void RegisterNetworkCategory() = 0;      // +0x08
    virtual void AssociateNetMessageWithChannel() = 0; // +0x10
    virtual void RegisterNetworkFieldSerializer() = 0; // +0x18
    virtual void RegisterNetworkArrayFieldSerializer() = 0; // +0x20
    virtual void FindNetworkGroup() = 0;             // +0x28
    virtual void RegisterNetworkMessage() = 0;       // +0x30
    virtual void UnregisterNetworkMessage() = 0;     // +0x38
    virtual void SerializeMessageInternal() = 0;     // +0x40
    virtual void UnserializeMessageInternal() = 0;   // +0x48
    virtual void AllocateAndCopyConstructNetMessage() = 0; // +0x50
    // src: guess - server.dll:0xa5b485 passes the registered descriptor before posting.
    virtual void PrepareNetworkMessage(struct INetworkMessageInternal* pMessage) = 0; // +0x58
    virtual void RegisterNetworkMessageFactory() = 0; // +0x60
    virtual void FindNetworkMessageGroup() = 0;      // +0x68
    virtual int FindNetworkMessagePartial(const char* pszName, bool bUnknown) = 0; // +0x70
    virtual void GetNetworkGroupCount() = 0;         // +0x78
    virtual void GetNetworkGroupName() = 0;          // +0x80
    virtual NetMessageHandle_t GetNetMessageHandle(int nId) = 0; // +0x88
};

extern INetworkMessages* g_pNetworkMessages;

namespace google { namespace protobuf { class Message; } }

struct IProtobufBinding {
    virtual void Destroy() = 0;                      // +0x00
    virtual void ParseFromBuffer() = 0;              // +0x08
    virtual void SerializeToBuffer() = 0;            // +0x10
    virtual const char* GetName() = 0;               // +0x18
    virtual NetMessageHandle_t GetNetMessageHandle() = 0; // +0x20
};

template <int ID, class T, int G, int R, int U>
struct CNetMessagePB {
    struct CProtobufBinding : public IProtobufBinding {
        virtual NetMessageHandle_t GetNetMessageHandle() override;

        // src: guess - Clone at binding slot +0x50. Leave virtual dispatch unmodelled
        // until the intervening interface methods are recovered.
        google::protobuf::Message* Clone(const google::protobuf::Message* pSrc);

        // src: guess - slot +0x60 copies the typed source into an existing message.
        void Copy(const google::protobuf::Message* pSrc, google::protobuf::Message* pDest) {
            static_cast<T*>(pDest)->CopyFrom(*static_cast<const T*>(pSrc));
        }

        // guess: s_strName - per-message cache of "<type name> [<id>]" that GetName() builds on first use and returns
        // as c_str() (client.dll GetName 0x08a5a0 tests the size field 0x10a8528 of std::string 0x10a8518; atexit
        // destructor 0xc70840; one such string per binding in client.dll 0xc70840.. and server.dll 0xc39150..).
        static std::string s_strName;
    };
};

template <int ID, class T, int G, int R, int U>
std::string CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::s_strName;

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
