// toolset 14.29.30037 /Ob3 ; generated message dtor compiled in the same TU so it inlines
// src: RTTI TItemSocket (scalar deleting destructor: inlined ~CProtoItemSocket_Spectator + ~Message)
#include "econ_gcmessages.pb.h"
class IItemSocket {
public:
    virtual ~IItemSocket() {}
};
template<class T> class TItemSocket : public IItemSocket {
public:
    T m_Proto;
};
TItemSocket<CProtoItemSocket_Spectator>* New() { return new TItemSocket<CProtoItemSocket_Spectator>; }
CProtoItemSocket_Spectator::~CProtoItemSocket_Spectator() { SharedDtor(); }
void CProtoItemSocket_Spectator::SharedDtor() { if (this != internal_default_instance()) delete socket_; }
