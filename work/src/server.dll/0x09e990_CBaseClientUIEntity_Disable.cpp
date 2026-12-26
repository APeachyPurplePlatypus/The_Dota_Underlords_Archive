// src: schema (CBaseClientUIEntity::m_bEnabled @ +0x638), RTTI (CPointClientUIWorldPanel)
#define GAME_DLL
#include "source2/networkvar.h"

class CBaseClientUIEntity {
public:
    typedef CBaseClientUIEntity ThisClass;

    virtual ~CBaseClientUIEntity() = 0;
    virtual void Vfn01() = 0;
    virtual void Vfn02() = 0;
    virtual void Vfn03() = 0;
    virtual void Vfn04() = 0;
    virtual void Vfn05() = 0;
    virtual void Vfn06() = 0;
    virtual void Vfn07() = 0;
    virtual void Vfn08() = 0;
    virtual void Vfn09() = 0;
    virtual void Vfn10() = 0;
    virtual void Vfn11() = 0;
    virtual void Vfn12() = 0;
    virtual void Vfn13() = 0;
    virtual void Vfn14() = 0;
    virtual void Vfn15() = 0;
    virtual void Vfn16() = 0;
    virtual void Vfn17() = 0;
    virtual void Vfn18() = 0;
    virtual void Vfn19() = 0;
    virtual void NetworkStateChanged(uint32_t offset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) = 0;

    void Disable();

    uint8_t m_baseFields[0x638 - sizeof(void*)];
    CNetworkVar(bool, m_bEnabled);
};

// src: guess - disables CBaseClientUIEntity/CPointClientUIWorldPanel via CNetworkVar
void CBaseClientUIEntity::Disable() {
    m_bEnabled = false;
}
