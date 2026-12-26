// src: schema - C_BaseModelEntity::m_clrRender (0x4eb), m_pClientAlphaProperty (0x6d8)
// src: guess - C_BaseModelEntity::InputAlpha clamps variant input to [0, 255] and updates render alpha (client.dll:0x600b50, 178 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

// src: guess - Source 2 typed input variant payload (fieldtype at +0x18, union payload at +0x10)
struct variant_t {
    void* m_pOwner;        // +0x00
    void* m_pMetadata;     // +0x08
    union {
        int32_t m_iVal;
        float m_flVal;
        double m_dbVal;
    };                     // +0x10
    uint16_t m_eFieldType; // +0x18

    int32_t Int() const {
        if (m_eFieldType == 1) {
            return static_cast<int32_t>(m_flVal);
        }
        if (m_eFieldType == 0x22) {
            return static_cast<int32_t>(m_dbVal);
        }
        return m_iVal;
    }
};
static_assert(offsetof(variant_t, m_iVal) == 0x10, "variant_t::m_iVal");
static_assert(offsetof(variant_t, m_eFieldType) == 0x18, "variant_t::m_eFieldType");

struct inputdata_t : variant_t {};

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

// src: schema - IClientAlphaProperty interface (SetAlpha at vtable slot 1, +0x08)
class IClientAlphaProperty {
public:
    virtual void GetOuter() = 0;
    virtual void SetAlpha(uint8_t nAlpha) = 0;
};

// src: schema - C_BaseModelEntity subset matching client.dll:0x600b50
class C_BaseModelEntity {
public:
    uint8_t m_baseEntityData[0x4eb];
    Color m_clrRender;                              // +0x4eb (alpha byte at +0x4ee)
    uint8_t m_renderProperties[0x6d8 - 0x4ef];
    IClientAlphaProperty* m_pClientAlphaProperty;   // +0x6d8

    uint8_t& ModifyRenderAlpha() { return m_clrRender.a; }
    void UpdateRenderState(); // src: client.dll:0x5de1f0

    // src: guess - clamps input to [0, 255], stores m_clrRender.a, updates alpha property, tail-calls 0x5de1f0
    void InputAlpha(inputdata_t& inputdata);
};
static_assert(offsetof(C_BaseModelEntity, m_clrRender) == 0x4eb, "m_clrRender");
static_assert(offsetof(C_BaseModelEntity, m_pClientAlphaProperty) == 0x6d8, "m_pClientAlphaProperty");

void C_BaseModelEntity::InputAlpha(inputdata_t& inputdata) {
    int32_t nVal = inputdata.Int() > 255 ? 255 : (inputdata.Int() < 0 ? 0 : inputdata.Int());
    uint8_t uVal = static_cast<uint8_t>(nVal);
    if (m_clrRender.a != uVal) {
        uint8_t& nAlpha = ModifyRenderAlpha();
        nAlpha = uVal;
        m_pClientAlphaProperty->SetAlpha(nAlpha);
        UpdateRenderState();
    }
}
