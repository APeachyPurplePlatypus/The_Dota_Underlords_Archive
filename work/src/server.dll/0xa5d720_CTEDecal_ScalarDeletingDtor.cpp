// src: RTTI CTEDecal (scalar deleting destructor: inlined ~CMsgTEDecal + ~CBaseTempEntity)
#include <stddef.h>
#include <stdint.h>
#include "te.pb.h"
struct CUtlSignalBase { ~CUtlSignalBase(); uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; };
class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}
    CUtlSignalBase m_Signal;
};
class CTEDecal : public CBaseTempEntity {
public:
    CMsgTEDecal m_Msg;
};
CTEDecal* New() { return new CTEDecal; }
CMsgTEDecal::~CMsgTEDecal() { SharedDtor(); }
void CMsgTEDecal::SharedDtor() { if (this != internal_default_instance()) delete origin_; if (this != internal_default_instance()) delete start_; }
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CUtlSignalBase) == 64, "CUtlSignalBase size");
