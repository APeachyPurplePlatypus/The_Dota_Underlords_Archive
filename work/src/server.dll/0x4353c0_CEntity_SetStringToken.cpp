// src: disasm (server.dll:0x4353c0, 135 B)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/interfaces/istringtokensystem.h"

struct NetStringToken_4353c0 {
    uint32_t m_nHashCode;
    NetStringToken_4353c0() : m_nHashCode(0) {}
    NetStringToken_4353c0(uint32_t h) : m_nHashCode(h) {}
    bool operator!=(const NetStringToken_4353c0& rhs) const { return rhs.m_nHashCode != m_nHashCode; }
};

class CEntity_4353c0 {
public:
    using ThisClass = CEntity_4353c0;
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void SetStringToken(const char* pszName);

    uint64_t m_aEntityState[(0x4a0 - 8) / 8];
    CNetworkVar(NetStringToken_4353c0, m_nToken);
};
static_assert(offsetof(CEntity_4353c0, m_nToken) == 0x4a0, "token");

void CEntity_4353c0::SetStringToken(const char* pszName) {
    NetStringToken_4353c0 tok(MakeStringToken(pszName).m_nHashCode);
    m_nToken = tok;
}
