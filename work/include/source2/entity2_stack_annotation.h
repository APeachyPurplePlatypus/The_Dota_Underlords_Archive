#pragma once
// src: RTTI (.?AV?$CStackAnnotation@PEAVCEntityInstance@@PEAV1@PEAUEntityIOOutputDesc_t@@PEAV?$CVariantBase@VCVariantDefaultAllocator@@@@MXXXX@@);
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

// The address of a stack slot of the function that is annotated. guess: member name
class CCallStackMarkerBase {
public:
    CCallStackMarkerBase() : m_pStackAddress(this) {} // client.dll:0xa6b561
    void* m_pStackAddress;
    void* m_pUnk08; // guess: the constructor does not set it. The size is only seen in the frame of client.dll:0xa6b510 (one slot with a variant).
};
class __declspec(dllimport) IStack_Annotation { // src: imp:tier0.dll!??0IStack_Annotation@@QEAA@AEBVCCallStackMarkerBase@@@Z
public:
    IStack_Annotation(const CCallStackMarkerBase& marker);
    virtual ~IStack_Annotation(); // slot 0: client.dll:0xa6b4d0
    virtual void Format(CFormatBuffer* pOut) const = 0; // slot 1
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

// src: RTTI, nine parameters, void for the unused ones: .?AV?$CStackAnnotation@PEAVCEntityInstance@@PEAV1@PEAUEntityIOOutputDesc_t@@
//      PEAV?$CVariantBase@VCVariantDefaultAllocator@@@@MXXXX@@, base .?AVIStack_Annotation@@ (client.dll:0xcaee58)
template <typename T0, typename T1 = void, typename T2 = void, typename T3 = void, typename T4 = void, typename T5 = void, typename T6 = void,
          typename T7 = void, typename T8 = void>
class CStackAnnotation;

template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CStackAnnotation<T0, T1, T2, T3, T4, void, void, void, void> : public IStack_Annotation {
public:
    CStackAnnotation(const char* pszLabel0, T0 val0, const char* pszLabel1, T1 val1, const char* pszLabel2,
                     T2 val2, const char* pszLabel3, T3 val3, const char* pszLabel4, T4 val4,
                     const CCallStackMarkerBase& marker = CCallStackMarkerBase())
        : IStack_Annotation(marker), m_pszLabel0(pszLabel0), m_Val0(val0), m_pszLabel1(pszLabel1), m_Val1(val1), m_pszLabel2(pszLabel2),
          m_Val2(val2), m_pszLabel3(pszLabel3), m_Val3(val3), m_pszLabel4(pszLabel4), m_Val4(val4) {}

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
