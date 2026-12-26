// src: RTTI (.?AVCItemSocket_AssetModifier@@, .?AVCItemSocket_Strange@@, .?AVCItemSocket_Spectator@@;
//            .?AV?$TItemSocket@VCProtoItemSocket_AssetModifier@@@@, ..._Strange, ..._Spectator)
//      server.dll:0x9be930, 0x9bea00, 0x9beb20 (195 B x3, 5ch x3)
//      client.dll:0x916ee0, 0x916fb0, 0x9170d0 (195 B x3, 5ch x3)
// Linked with /GL and --protobuf-obj econ_gcmessages@NONE so the real generated CProtoItemSocket_*
// destructors and SharedDtor bodies inline naturally via LTCG with zero duplicated protobuf definitions.

#include "econ_gcmessages.pb.h"

class IItemSocket {
public:
    virtual ~IItemSocket() {}
};

template <class T>
class TItemSocket : public IItemSocket {
public:
    T m_Proto;
};

class CItemSocket_AssetModifier : public TItemSocket<CProtoItemSocket_AssetModifier> {};
class CItemSocket_Strange : public TItemSocket<CProtoItemSocket_Strange> {};
class CItemSocket_Spectator : public TItemSocket<CProtoItemSocket_Spectator> {};

CItemSocket_AssetModifier* NewItemSocket_AssetModifier() { return new CItemSocket_AssetModifier; }
CItemSocket_Strange* NewItemSocket_Strange() { return new CItemSocket_Strange; }
CItemSocket_Spectator* NewItemSocket_Spectator() { return new CItemSocket_Spectator; }
