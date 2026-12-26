// toolset 14.29.30037 /Ob3 ; generated message dtor compiled in the same TU so it inlines
// src: RTTI CItemSocket_AssetModifier (scalar deleting destructor: inlined ~CProtoItemSocket_AssetModifier + ~Message)
#include "econ_gcmessages.pb.h"
class IItemSocket {
public:
    virtual ~IItemSocket() {}
};
class CItemSocket_AssetModifier : public IItemSocket {
public:
    CProtoItemSocket_AssetModifier m_Proto;
};
CItemSocket_AssetModifier* New() { return new CItemSocket_AssetModifier; }
CProtoItemSocket_AssetModifier::~CProtoItemSocket_AssetModifier() { SharedDtor(); }
void CProtoItemSocket_AssetModifier::SharedDtor() { if (this != internal_default_instance()) delete socket_; }
