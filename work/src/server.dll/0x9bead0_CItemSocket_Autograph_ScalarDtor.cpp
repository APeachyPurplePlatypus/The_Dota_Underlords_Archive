// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CItemSocket_Autograph / TItemSocket<CProtoItemSocket_Autograph> scalar deleting dtor (server.dll:0x9bead0; client.dll twin 0x917080)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
class CProtoItemSocket_Autograph {
public:
    virtual ~CProtoItemSocket_Autograph();
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
};
class IItemSocket {
public:
    virtual ~IItemSocket() {}
};
class CItemSocket_Autograph : public IItemSocket {
public:
    CProtoItemSocket_Autograph m_Proto;
};
static_assert(sizeof(CItemSocket_Autograph) == 0x38, "size");
CItemSocket_Autograph g_Socket;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CProtoItemSocket_Autograph) == 48, "CProtoItemSocket_Autograph size");
