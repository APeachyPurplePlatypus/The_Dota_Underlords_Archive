#pragma once
// src: RTTI (.?AV?$CStackAnnotation@PEAVCEntityInstance@@PEAV1@PEAUEntityIOOutputDesc_t@@PEAV?$CVariantBase@VCVariantDefaultAllocator@@@@M@@);
//      schema (CEntityInstance +0x10 m_pEntity, CEntityIdentity +0x18 m_name, +0x20 m_designerName via entity_common.h);
//      str ("%s : \"%s\"[%s]", "%s : <NULL>", "%s : \"%s\"", "%s : <conversion failure>", "%s : <void>", "%s : %f");
//      disasm server.dll:0xb351d0 / client.dll:0xa6bac0 (395 B x2).
// Standalone Source 2 entity2 CStackAnnotation header (reads entity_common.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"

struct CFormatBuffer {
    void AppendFormat(const char* pszFormat, ...);
};

struct EntityIOOutputDesc_t {
    const char* m_pName; // +0x00
};
static_assert(offsetof(EntityIOOutputDesc_t, m_pName) == 0x00, "EntityIOOutputDesc_t::m_pName");

#include "variant.h" // class CVariantBase<class CVariantDefaultAllocator> (RTTI class keys; rt1 2026-11-29)

class CStackAnnotationBase {
public:
    virtual void Format(CFormatBuffer* pOut) const = 0;
};

static inline void FormatAnnotationValue(CFormatBuffer* pOut, const char* pszLabel, CEntityInstance* pEnt) {
    if (pEnt) {
        CEntityIdentity* pId = pEnt->m_pEntity;
        pOut->AppendFormat(
            "%s : \"%s\"[%s]",
            pszLabel,
            pId->m_name ? pId->m_name : "",
            pId->m_designerName ? pId->m_designerName : "");
    } else {
        pOut->AppendFormat("%s : <NULL>", pszLabel, pEnt);
    }
}

static inline void FormatAnnotationValue(CFormatBuffer* pOut, const char* pszLabel, EntityIOOutputDesc_t* pDesc) {
    if (pDesc) {
        pOut->AppendFormat("%s : \"%s\"", pszLabel, pDesc->m_pName);
    } else {
        pOut->AppendFormat("%s : <NULL>", pszLabel, pDesc);
    }
}

static inline void FormatAnnotationValue(CFormatBuffer* pOut, const char* pszLabel, CVariantBase<CVariantDefaultAllocator>* pVar) {
    if (pVar) {
        if (pVar->m_type != 0) {
            char szBuf[256];
            if (!pVar->ToString(szBuf, 256)) {
                pOut->AppendFormat("%s : <conversion failure>", pszLabel);
            }
        } else {
            pOut->AppendFormat("%s : <void>", pszLabel);
        }
    } else {
        pOut->AppendFormat("%s : <NULL>", pszLabel, pVar);
    }
}

static inline void FormatAnnotationValue(CFormatBuffer* pOut, const char* pszLabel, float flVal) {
    pOut->AppendFormat("%s : %f", pszLabel, flVal);
}

template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CStackAnnotation : public CStackAnnotationBase {
public:
    const char* m_pszLabel0;
    T0 m_Val0;
    const char* m_pszLabel1;
    T1 m_Val1;
    const char* m_pszLabel2;
    T2 m_Val2;
    const char* m_pszLabel3;
    T3 m_Val3;
    const char* m_pszLabel4;
    T4 m_Val4;

    void Format(CFormatBuffer* pOut) const override {
        FormatAnnotationValue(pOut, m_pszLabel0, m_Val0);
        FormatAnnotationValue(pOut, m_pszLabel1, m_Val1);
        FormatAnnotationValue(pOut, m_pszLabel2, m_Val2);
        FormatAnnotationValue(pOut, m_pszLabel3, m_Val3);
        FormatAnnotationValue(pOut, m_pszLabel4, m_Val4);
    }
};
