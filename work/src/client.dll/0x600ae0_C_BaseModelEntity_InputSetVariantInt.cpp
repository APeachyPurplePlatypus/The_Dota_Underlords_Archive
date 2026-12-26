// src: guess - C_BaseModelEntity input handler forwarding variant_t integer value after guard check (client.dll:0x600ae0, 109 B)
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

// src: schema - C_BaseModelEntity subset matching client.dll:0x600ae0
class C_BaseModelEntity {
public:
    bool CanApplyVariantValue();      // src: client.dll:0xa68690
    void ApplyVariantInt(int32_t n);  // src: client.dll:0x6009f0

    // src: guess - forwards inputdata.Int() to 0x6009f0 if 0xa68690 succeeds
    void InputSetVariantInt(inputdata_t& inputdata);
};

void C_BaseModelEntity::InputSetVariantInt(inputdata_t& inputdata) {
    if (CanApplyVariantValue()) {
        ApplyVariantInt(inputdata.Int());
    }
}
