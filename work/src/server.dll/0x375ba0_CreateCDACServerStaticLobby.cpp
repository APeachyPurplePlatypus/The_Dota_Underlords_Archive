// src: RTTI (.?AVCDACServerStaticLobby@@, .?AV?$CProtoBufSharedObject@VCSODACServerStaticLobby@@$0GJ@@GCSDK@@)
// Reconstructed factory for CDACServerStaticLobby (server.dll:0x375ba0, 79 B).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void operator delete(void* pMem) noexcept {}

namespace GCSDK {
class CSharedObject {
public:
    virtual ~CSharedObject() {}
};

template <typename T, int nTypeID>
class CProtoBufSharedObject : public CSharedObject {
public:
    T m_Obj;
};
} // namespace GCSDK

class CSODACServerStaticLobby {
public:
    CSODACServerStaticLobby(); // server.dll:0x570570 (199 B)
    uint8_t m_aProtoStorage[0x90];
};
static_assert(sizeof(CSODACServerStaticLobby) == 0x90, "CSODACServerStaticLobby size");

class CDACServerStaticLobby : public GCSDK::CProtoBufSharedObject<CSODACServerStaticLobby, 105> {
public:
    CDACServerStaticLobby() {}
};
static_assert(sizeof(CDACServerStaticLobby) == 0x98, "CDACServerStaticLobby size");

// src: guess - factory function creating a new CDACServerStaticLobby shared object
GCSDK::CSharedObject* CreateCDACServerStaticLobby() {
    return new CDACServerStaticLobby();
}
