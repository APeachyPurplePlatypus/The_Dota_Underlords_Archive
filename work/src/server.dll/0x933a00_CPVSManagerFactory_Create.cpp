// src: RTTI (CGameSystemReallocatingFactory<CPVSManager, IPVSManager>, CPVSManager : CAutoGameSystem, IPVSManager), server.dll:0x933a00 (87 B)
#include "source2/entity_common.h"

class IPVSManager {
public:
    virtual ~IPVSManager() {}
};

class CPVSManager : public CAutoGameSystem, public IPVSManager {
public:
    void* m_pReserved18;
};
static_assert(sizeof(CPVSManager) == 0x20, "CPVSManager size");

template class CGameSystemReallocatingFactory<CPVSManager, CAutoGameSystem>;
