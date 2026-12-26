// src: RTTI CGameMsg_k_EMsg* scalar deleting destructor (generated sweep: manager lookup, Remove(id, this), base vptr restore)
#include <stddef.h>
void operator delete(void*, size_t);
struct IGameMessageBufferHandler { virtual ~IGameMessageBufferHandler() {} };
struct CMsgRegistry { void Remove(int nMsg, void* pMsg); };
CMsgRegistry* GetMsgRegistry();
template <int kTag>
class CCls_654cd0 : public IGameMessageBufferHandler { // client.dll 0x654cd0
public:
    virtual ~CCls_654cd0() { GetMsgRegistry()->Remove(16, this); }
};
template class CCls_654cd0<0>;
template <int kTag>
class CCls_66d780 : public IGameMessageBufferHandler { // client.dll 0x66d780
public:
    virtual ~CCls_66d780() { GetMsgRegistry()->Remove(30, this); }
};
template class CCls_66d780<0>;
template <int kTag>
class CCls_66d890 : public IGameMessageBufferHandler { // client.dll 0x66d890
public:
    virtual ~CCls_66d890() { GetMsgRegistry()->Remove(15, this); }
};
template class CCls_66d890<0>;
template <int kTag>
class CCls_6703e0 : public IGameMessageBufferHandler { // client.dll 0x6703e0
public:
    virtual ~CCls_6703e0() { GetMsgRegistry()->Remove(24, this); }
};
template class CCls_6703e0<0>;
template <int kTag>
class CCls_671cd0 : public IGameMessageBufferHandler { // client.dll 0x671cd0
public:
    virtual ~CCls_671cd0() { GetMsgRegistry()->Remove(26, this); }
};
template class CCls_671cd0<0>;
template <int kTag>
class CCls_679fa0 : public IGameMessageBufferHandler { // client.dll 0x679fa0
public:
    virtual ~CCls_679fa0() { GetMsgRegistry()->Remove(38, this); }
};
template class CCls_679fa0<0>;
template <int kTag>
class CCls_6c0e90 : public IGameMessageBufferHandler { // client.dll 0x6c0e90
public:
    virtual ~CCls_6c0e90() { GetMsgRegistry()->Remove(11, this); }
};
template class CCls_6c0e90<0>;
template <int kTag>
class CCls_6c1140 : public IGameMessageBufferHandler { // client.dll 0x6c1140
public:
    virtual ~CCls_6c1140() { GetMsgRegistry()->Remove(10, this); }
};
template class CCls_6c1140<0>;
template <int kTag>
class CCls_6c1260 : public IGameMessageBufferHandler { // client.dll 0x6c1260
public:
    virtual ~CCls_6c1260() { GetMsgRegistry()->Remove(19, this); }
};
template class CCls_6c1260<0>;
template <int kTag>
class CCls_6c1380 : public IGameMessageBufferHandler { // client.dll 0x6c1380
public:
    virtual ~CCls_6c1380() { GetMsgRegistry()->Remove(22, this); }
};
template class CCls_6c1380<0>;
template <int kTag>
class CCls_6c14b0 : public IGameMessageBufferHandler { // client.dll 0x6c14b0
public:
    virtual ~CCls_6c14b0() { GetMsgRegistry()->Remove(18, this); }
};
template class CCls_6c14b0<0>;
template <int kTag>
class CCls_6c15d0 : public IGameMessageBufferHandler { // client.dll 0x6c15d0
public:
    virtual ~CCls_6c15d0() { GetMsgRegistry()->Remove(29, this); }
};
template class CCls_6c15d0<0>;
template <int kTag>
class CCls_6c16f0 : public IGameMessageBufferHandler { // client.dll 0x6c16f0
public:
    virtual ~CCls_6c16f0() { GetMsgRegistry()->Remove(14, this); }
};
template class CCls_6c16f0<0>;
template <int kTag>
class CCls_6c1830 : public IGameMessageBufferHandler { // client.dll 0x6c1830
public:
    virtual ~CCls_6c1830() { GetMsgRegistry()->Remove(13, this); }
};
template class CCls_6c1830<0>;
template <int kTag>
class CCls_6c1900 : public IGameMessageBufferHandler { // client.dll 0x6c1900
public:
    virtual ~CCls_6c1900() { GetMsgRegistry()->Remove(37, this); }
};
template class CCls_6c1900<0>;
template <int kTag>
class CCls_6c19d0 : public IGameMessageBufferHandler { // client.dll 0x6c19d0
public:
    virtual ~CCls_6c19d0() { GetMsgRegistry()->Remove(28, this); }
};
template class CCls_6c19d0<0>;
template <int kTag>
class CCls_6c1b00 : public IGameMessageBufferHandler { // client.dll 0x6c1b00
public:
    virtual ~CCls_6c1b00() { GetMsgRegistry()->Remove(21, this); }
};
template class CCls_6c1b00<0>;
