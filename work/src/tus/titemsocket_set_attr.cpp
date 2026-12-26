// src: RTTI (.?AV?$TItemSocket@VCProtoItemSocket_Color@@@@;
//      server.dll:0x9c96b0 / client.dll:0x91f9a0, 257 B x2 = 514 B).
//      TItemSocket<T>::SetAttributeByName(const char* pszName) using std::string SSO.

#include <stddef.h>
#include <stdint.h>
#include <string>

struct ISocketAttrTarget {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void ApplyAttribute(void* pSocket, const void* pAttr); // slot 18 (+0x90)
};

struct ISocketAttrRegistry {
    const void* FindAttribute(const std::string& name); // src: server.dll:0xaa1510
};

struct SocketAttrBinding_t {
    ISocketAttrRegistry* m_pRegistry;
    ISocketAttrTarget* m_pTarget;
};

class ISocketAttrHost {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual SocketAttrBinding_t* GetAttrBinding(SocketAttrBinding_t* pOut); // slot 23 (+0xb8)
};

struct CProtoItemSocket_Color {};

template <class T>
class TItemSocketAttrView {
public:
    virtual ~TItemSocketAttrView() {}
    void SetAttributeByName(const char* pszName);

    ISocketAttrHost m_AttrHost; // +0x08
};

template <class T>
void TItemSocketAttrView<T>::SetAttributeByName(const char* pszName) {
    SocketAttrBinding_t binding;
    ISocketAttrRegistry* pReg = m_AttrHost.GetAttrBinding(&binding)->m_pRegistry;
    const void* pAttr = pReg->FindAttribute(pszName);
    m_AttrHost.GetAttrBinding(&binding)->m_pTarget->ApplyAttribute(&m_AttrHost, pAttr);
}

template void TItemSocketAttrView<CProtoItemSocket_Color>::SetAttributeByName(const char*);
