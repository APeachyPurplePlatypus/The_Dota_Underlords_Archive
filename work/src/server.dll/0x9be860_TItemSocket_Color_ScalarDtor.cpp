// toolset 14.29.30037 /Ob3 ; generated message dtor compiled in the same TU so it inlines
// src: RTTI TItemSocket (scalar deleting destructor: inlined ~CProtoItemSocket_Color + ~Message)
#include "econ_gcmessages.pb.h"
class IItemSocket {
public:
    virtual ~IItemSocket() {}
};
template<class T> class TItemSocket : public IItemSocket {
public:
    T m_Proto;
};
TItemSocket<CProtoItemSocket_Color>* New() { return new TItemSocket<CProtoItemSocket_Color>; }
CProtoItemSocket_Color::~CProtoItemSocket_Color() { SharedDtor(); }
void CProtoItemSocket_Color::SharedDtor() { if (this != internal_default_instance()) delete socket_; }
