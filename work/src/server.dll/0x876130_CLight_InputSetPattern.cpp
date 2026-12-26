// src: schema (work/schemas/server.dll.json: CLight 0x458, base CPointEntity: m_iStyle +0x440,
//      m_iDefaultStyle +0x444, m_iszPattern +0x448, m_iCurrentFade +0x450, m_iTargetFade +0x451);
//      public Source SDK game/server/lights.cpp CLight::InputSetPattern; server.dll:0x876130 (209 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/entity_io.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

class IVEngineServerLightStyle {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1a() = 0; virtual void Slot1b() = 0;
    virtual void Slot1c() = 0; virtual void Slot1d() = 0; virtual void Slot1e() = 0; virtual void Slot1f() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void LightStyle(int32_t nStyle, const char* pszPattern) = 0; // slot 37 (+0x128)
};

extern IVEngineServerLightStyle* engine; // src: server.dll:0x12b5fb8

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_spawnflags)

class CLight : public CPointEntity {
public:
    void InputSetPattern(inputdata_t& inputdata);

    int32_t m_iStyle;          // +0x440
    int32_t m_iDefaultStyle;   // +0x444
    CUtlSymbolLarge m_iszPattern; // +0x448
    int8_t m_iCurrentFade;     // +0x450
    int8_t m_iTargetFade;      // +0x451
};
static_assert(offsetof(CLight, m_iStyle) == 0x440, "CLight::m_iStyle");
static_assert(offsetof(CLight, m_iszPattern) == 0x448, "CLight::m_iszPattern");
static_assert(sizeof(CLight) == 0x458, "CLight size");

void CLight::InputSetPattern(inputdata_t& inputdata) {
    CUtlSymbolLarge iszPattern = AllocPooledString(InputValueString(inputdata.value));
    IVEngineServerLightStyle* pEngine = engine;
    m_iszPattern = iszPattern;
    pEngine->LightStyle(m_iStyle, m_iszPattern.String());
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(m_spawnflags, m_spawnflags & ~1u);
}
