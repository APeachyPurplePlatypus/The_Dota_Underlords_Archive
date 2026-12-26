// toolset 14.29.30037 /Ob3 ; generated message dtor compiled in the same TU so it inlines
// src: RTTI CItemSocket_Effect (scalar deleting destructor: inlined ~CProtoItemSocket_Effect + ~Message)
#include "econ_gcmessages.pb.h"
class IItemSocket {
public:
    virtual ~IItemSocket() {}
};
class CItemSocket_Effect : public IItemSocket {
public:
    CProtoItemSocket_Effect m_Proto;
};
CItemSocket_Effect* New() { return new CItemSocket_Effect; }
CProtoItemSocket_Effect::~CProtoItemSocket_Effect() { SharedDtor(); }
void CProtoItemSocket_Effect::SharedDtor() { if (this != internal_default_instance()) delete socket_; }
