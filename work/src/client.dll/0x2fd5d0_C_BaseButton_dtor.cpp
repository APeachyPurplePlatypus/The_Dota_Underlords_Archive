// src: RTTI .?AVC_BaseButton@@, .?AVC_ButtonTimed@@; schema (C_BaseButton 0x6f8, C_ButtonTimed 0x708);
//      client.dll:0x2fd5d0 (210 B) & client.dll:0x7e1110 (210 B) scalar deleting destructors.
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "include/w193_entity_lookup.h"

void __cdecl operator delete(void* pMem, size_t nSize) noexcept;

void GlowProperty_SetGlowing(CGlowProperty* pGlow, bool bGlowing);

class C_BaseToggle : public C_BaseModelEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override;
};
static_assert(sizeof(C_BaseToggle) == 0x6e8, "C_BaseToggle size");

class C_BaseButton : public C_BaseToggle {
public:
    C_BaseButton();
    CSchemaClassBinding* Schema_DynamicBinding() override;
    ~C_BaseButton() override {
        if (C_BaseEntity* pGlowEnt = GameEntityFromHandle(m_glowEntity)) {
            GlowProperty_SetGlowing(&static_cast<C_BaseModelEntity*>(pGlowEnt)->m_Glow, false);
        }
    }

    CHandle<C_BaseModelEntity> m_glowEntity; // +0x6e8
    bool m_usable;                           // +0x6ec
    CUtlSymbolLarge m_szDisplayText;         // +0x6f0
};
static_assert(offsetof(C_BaseButton, m_glowEntity) == 0x6e8, "C_BaseButton::m_glowEntity");
static_assert(sizeof(C_BaseButton) == 0x6f8, "C_BaseButton size");

class C_ButtonTimed : public C_BaseButton {
public:
    C_ButtonTimed();
    CSchemaClassBinding* Schema_DynamicBinding() override;

    CUtlSymbolLarge m_sUseString;    // +0x6f8
    CUtlSymbolLarge m_sUseSubString; // +0x700
};
static_assert(sizeof(C_ButtonTimed) == 0x708, "C_ButtonTimed size");

C_BaseButton::C_BaseButton() {}
C_ButtonTimed::C_ButtonTimed() {}