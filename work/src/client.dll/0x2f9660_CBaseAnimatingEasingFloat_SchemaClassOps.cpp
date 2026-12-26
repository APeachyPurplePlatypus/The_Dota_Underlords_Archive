// src: RTTI (.?AUCBaseAnimatingEasingFloat_t@@, vtable client.dll:0xd8f318),
//      schema (work/schemas/client.dll.json: CBaseAnimatingEasingFloat_t, sizeof 48, bases [])
// client.dll:0x2f9660 (484 B): SchemaVirtualValueClassDeleteOps<CBaseAnimatingEasingFloat_t>.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/schemasystem/schema_class_binding.h"

struct SchemaUtlString_t {
    char* m_pString;
    SchemaUtlString_t() : m_pString(nullptr) {}
    ~SchemaUtlString_t() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge();                                               // src: client.dll:0xaf4d00
    void Set(const char* pValue);                               // src: client.dll:0xbf7c40
    bool IsEqual(const SchemaUtlString_t& other) const;         // src: client.dll:0xbf6610
    SchemaUtlString_t& operator=(const SchemaUtlString_t& src); // src: client.dll:0xbf6490
};
static_assert(sizeof(SchemaUtlString_t) == 8, "SchemaUtlString_t size");

struct EasingCurveBase_t {
    float m_flCurveParams[6];
    void Init(float flParam); // src: client.dll:0xae41b0
};

struct CBaseAnimatingEasingFloat_t {
    CBaseAnimatingEasingFloat_t() {
        {
            SchemaUtlString_t tmp;
            tmp.Set(nullptr);
            char* pNew = tmp.m_pString;
            if (m_sName.m_pString) {
                m_sName.Purge();
            }
            m_sName.m_pString = pNew;
            tmp.m_pString = nullptr;
        }
        m_Curve.Init(5.0f);
        m_flGoal = 1.0f;
    }
    CBaseAnimatingEasingFloat_t& operator=(const CBaseAnimatingEasingFloat_t& src) {
        if (!m_sName.IsEqual(src.m_sName)) {
            m_sName = src.m_sName;
        }
        memcpy(&m_Curve, &src.m_Curve, sizeof(m_Curve));
        if (src.m_flGoal != m_flGoal) {
            m_flGoal = src.m_flGoal;
        }
        return *this;
    }

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    SchemaUtlString_t m_sName; // +0x08
    EasingCurveBase_t m_Curve; // +0x10
    float m_flGoal;            // +0x28
};
static_assert(sizeof(CBaseAnimatingEasingFloat_t) == 0x30, "CBaseAnimatingEasingFloat_t size");

template void* SchemaVirtualValueClassDeleteOps<CBaseAnimatingEasingFloat_t>(int, void*, const void*);
