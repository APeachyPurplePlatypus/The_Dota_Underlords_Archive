#pragma once

struct SocketDescString; // econ_item_socket_empty_g10.h

// src: RTTI - .?AVIItemSocket@@ and .?AVCItemSocket_Empty@@
class IItemSocket {
public:
    virtual ~IItemSocket() = default;
    // src: guess - slot 1 (server 0x9ca090) creates a socket and copies its serialized state.
    virtual IItemSocket* Clone() const = 0;
    virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0;
    virtual void v07() = 0; virtual void v08() = 0;
    virtual void GetBaseImagePath(SocketDescString* pOutImage, SocketDescString* pOutOverlay) const = 0; // slot 9 (+0x48) guess: name; server.dll:0x9cbea0, 0x9ccb60
    virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual int GetGemDefIndex() const = 0;             // slot 13 (+0x68) guess: name; 0 = none (server.dll:0x9970de)
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual int GetSocketType() const = 0;              // slot 19 (+0x98) guess: name; 3 has a "strange_type" (server.dll:0x997100)
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0;
    virtual int GetGemInt(const char* pszKey) const = 0; // slot 23 (+0xb8) guess: name (server.dll:0x997114)
};

// src: RTTI - CAttributeIterator_GetTypedAttributeValue<CAttribute_Socket, CAttribute_Socket>
class CAttribute_Socket {
public:
    CAttribute_Socket() : m_pSocket(nullptr) {}
    ~CAttribute_Socket() { delete m_pSocket; }

    const IItemSocket* GetSocket() const { return m_pSocket; }

    void CopyFrom(const CAttribute_Socket& value) {
        m_pSocket = value.m_pSocket->Clone();
    }

private:
    IItemSocket* m_pSocket;
};
static_assert(sizeof(CAttribute_Socket) == sizeof(IItemSocket*), "socket attribute");

// What CEconItem::GetSocketInfo reports. guess: all names.
struct EconItemSocketInfo_t {
    int32_t m_nSocketType;    // +0x00
    int32_t m_nGemDefIndex;   // +0x04 -1 = none
    int32_t m_nUnknown08;     // +0x08 not written by server.dll:0x996e70
    int32_t m_nStrangeType;   // +0x0c -1 = none
    bool m_bGemNotRemovable;  // +0x10
    bool m_bHasSocket;        // +0x11
};
