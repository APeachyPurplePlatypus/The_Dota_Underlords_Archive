// src: RTTI CTEBeamEnts (scalar deleting destructor: inlined ~CMsgTEBeamEnts + ~CBaseTempEntity)
// toolset 14.29.30037 /Ob3 ; the generated message dtor is compiled in the same TU so it inlines
#include <stddef.h>
#include <stdint.h>
#include "te.pb.h"
struct CUtlSignalBase { ~CUtlSignalBase(); uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; };
class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}
    CUtlSignalBase m_Signal;
};
class CTEBeamEnts : public CBaseTempEntity {
public:
    CMsgTEBeamEnts m_Msg;
};
CTEBeamEnts* New() { return new CTEBeamEnts; }
CMsgTEBeamEnts::~CMsgTEBeamEnts() { SharedDtor(); }
void CMsgTEBeamEnts::SharedDtor() { if (this != internal_default_instance()) delete base_; }
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CUtlSignalBase) == 64, "CUtlSignalBase size");
