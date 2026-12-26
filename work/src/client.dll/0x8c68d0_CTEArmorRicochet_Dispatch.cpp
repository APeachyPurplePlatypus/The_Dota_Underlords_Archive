// src: RTTI (CTEArmorRicochet, client.dll:0x8c68d0, 81 B — C_BaseTempEntity dispatch family, 26 twins)
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stdint.h>

struct IClientUnknown {
    virtual void v0();
};

struct IClientNetworkable {
    virtual void Release();
};

struct CBaseTempEntityDispatchDesc {
    void* m_pEntity;
    void (*m_pfnCallback)(void*, void*);
};

class ITempEntsSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void DispatchTempEntity(IClientNetworkable* pNet, const CBaseTempEntityDispatchDesc* pDesc, void* pFilter, int nFlags); // slot 12 (+0x60)
};

extern ITempEntsSystem* g_pTempEnts;
extern void* g_pTempEntFilter;

void* GetTempEntityPayload(void* pSelf);
void TEArmorRicochet_Callback(void* pFilter, void* pData);

// src: RTTI .?AVCTEArmorRicochet@@
class CTEArmorRicochet : public IClientUnknown, public IClientNetworkable {
public:
    void DispatchEffect();
};

void CTEArmorRicochet::DispatchEffect() {
    CBaseTempEntityDispatchDesc desc;
    desc.m_pfnCallback = &TEArmorRicochet_Callback;
    desc.m_pEntity = GetTempEntityPayload(this);
    g_pTempEnts->DispatchTempEntity(static_cast<IClientNetworkable*>(this), &desc, g_pTempEntFilter, 0);
}
