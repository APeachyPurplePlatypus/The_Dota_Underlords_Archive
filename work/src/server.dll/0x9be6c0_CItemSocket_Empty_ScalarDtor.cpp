// toolset 14.29.30037 /Ob3 ; generated message dtor compiled in the same TU so it inlines
// src: RTTI CItemSocket_Empty (scalar deleting destructor: inlined ~CProtoItemSocket_Empty + ~Message)
#include "econ_gcmessages.pb.h"
class IItemSocket {
public:
    virtual ~IItemSocket() {}
};
class CItemSocket_Empty : public IItemSocket {
public:
    CProtoItemSocket_Empty m_Proto;
};
CItemSocket_Empty* New() { return new CItemSocket_Empty; }
CProtoItemSocket_Empty::~CProtoItemSocket_Empty() { SharedDtor(); }
void CProtoItemSocket_Empty::SharedDtor() { if (this != internal_default_instance()) delete socket_; }
