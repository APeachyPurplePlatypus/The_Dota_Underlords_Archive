// src: RTTI CTEEffectDispatch (scalar deleting destructor: inlined ~CMsgTEEffectDispatch + ~CBaseTempEntity)
#include <stddef.h>
#include <stdint.h>
#include "te.pb.h"
struct CUtlSignalBase { ~CUtlSignalBase(); uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; };
class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}
    CUtlSignalBase m_Signal;
};
class CTEEffectDispatch : public CBaseTempEntity {
public:
    CMsgTEEffectDispatch m_Msg;
};
CTEEffectDispatch* New() { return new CTEEffectDispatch; }
CMsgTEEffectDispatch::~CMsgTEEffectDispatch() { SharedDtor(); }
void CMsgTEEffectDispatch::SharedDtor() { if (this != internal_default_instance()) delete effectdata_; }
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CUtlSignalBase) == 64, "CUtlSignalBase size");
