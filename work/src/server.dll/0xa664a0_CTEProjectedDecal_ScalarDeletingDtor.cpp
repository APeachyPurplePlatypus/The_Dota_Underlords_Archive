// src: RTTI CTEProjectedDecal (scalar deleting destructor: inlined ~CMsgTEProjectedDecal + ~CBaseTempEntity)
#include <stddef.h>
#include <stdint.h>
#include "te.pb.h"
struct CUtlSignalBase { ~CUtlSignalBase(); uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; };
class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}
    CUtlSignalBase m_Signal;
};
class CTEProjectedDecal : public CBaseTempEntity {
public:
    CMsgTEProjectedDecal m_Msg;
};
CTEProjectedDecal* New() { return new CTEProjectedDecal; }
CMsgTEProjectedDecal::~CMsgTEProjectedDecal() { SharedDtor(); }
void CMsgTEProjectedDecal::SharedDtor() { if (this != internal_default_instance()) delete origin_; if (this != internal_default_instance()) delete angles_; }
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CUtlSignalBase) == 64, "CUtlSignalBase size");
