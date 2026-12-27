#pragma once
// The ONE declaration of the entity I/O value and of the input-handler argument (rt1, 2026-11-29; replaces the plain
// `struct CVariant` / `struct inputdata_t` of server_fog.h, the `CVariantBase<>` / `InputData_t` pair of entity_io.h
// and the stand-in of entity2_stack_annotation.h).
// src: RTTI .?AV?$CEntityOutputTemplate@V?$CVariantBase@VCVariantDefaultAllocator@@@@@@ and
//      .?AV?$CStackAnnotation@PEAVCEntityInstance@@PEAV1@PEAUEntityIOOutputDesc_t@@PEAV?$CVariantBase@VCVariantDefaultAllocator@@@@MXXXX@@
//      (both names are CLASSES: class key V); schema atomic "CVariantBase" (0x10 B) with class argument
//      "CVariantDefaultAllocator"; mac552 __PRETTY_FUNCTION__ "void CBaseAnimating::InputSetSequence(CEntityInstance *,
//      CEntityInstance *, CEntityInstance *, const CVariant &)" (the value is spelled CVariant in handler signatures);
//      public Source 2 SDK public/variant.h (`class CVariantDefaultAllocator`, `template <typename CValueAllocator =
//      CVariantDefaultAllocator> class CVariantBase`, `typedef CVariantBase<> CVariant;`, members m_type / m_flags,
//      CV_FREE = 0x01) and public/datamap.h (`struct inputdata_t;`, `typedef void (CBaseEntity::*inputfunc_t)(inputdata_t &data);`).
//      No name `InputData_t` exists in this build's RTTI, strings or mac / Linux type names: it was a private
//      spelling chosen to avoid a clash with server_fog.h.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "tier0_memalloc.h"
#include "fieldtype.h"

class CEntityInstance;
typedef struct HSCRIPT__* HSCRIPT; // as in vscript/hscript.h

// src: public Source 2 SDK public/variant.h (the default allocator frees through the process allocator).
class CVariantDefaultAllocator {
public:
    static void* Allocate(uint32_t nSize) { return g_pMemAlloc->Alloc(nSize); }
    static void Free(void* pMemory) { g_pMemAlloc->Free(pMemory); }
};

// src: public Source 2 SDK public/variant.h (8-byte payload, field type, flags; flag bit 0 = CV_FREE: the payload is
//      owned by the variant). The payload member names other than m_pszString / m_pData are this project's
//      (guess: the SDK calls them m_float32, m_float64, m_int32, m_bool).
template <typename CValueAllocator = CVariantDefaultAllocator>
class CVariantBase {
public:
    CVariantBase() : m_type(0), m_flags(0) { m_u64 = 0; }
    // src: public Source 2 SDK public/variant.h (the string is not copied: server.dll:0xb1b371)
    explicit CVariantBase(const char* pszValue) : m_type(FIELD_CSTRING), m_flags(0) { m_pszString = pszValue; }
    // src: public Source 2 SDK public/variant.h; server.dll:0xb19cc2 (type and flags in one store)
    explicit CVariantBase(HSCRIPT hScript) : m_type(FIELD_HSCRIPT), m_flags(0) { m_pData = hScript; }
    // src: public Source 2 SDK public/variant.h; client.dll:0xa688a0 (type FIELD_INT32, flags 0)
    explicit CVariantBase(int32_t nValue) : m_type(FIELD_INT32), m_flags(0) { m_nValue = nValue; }
    // src: public Source 2 SDK public/variant.h; client.dll:0x277df0, server.dll:0x3b8950 (types FIELD_FLOAT32 and FIELD_BOOLEAN)
    explicit CVariantBase(float flValue) : m_type(FIELD_FLOAT32), m_flags(0) { m_flValue = flValue; }
    explicit CVariantBase(bool bValue) : m_type(FIELD_BOOLEAN), m_flags(0) { m_bValue = bValue; }
    // src: public Source 2 SDK public/variant.h; client.dll:0xa6b632 (type and flags are cleared, the payload is not)
    CVariantBase(const CVariantBase& variant) : m_type(0), m_flags(0) { variant.AssignTo(this); }
    ~CVariantBase() { Clear(); }

    // src: public Source 2 SDK public/variant.h; client.dll:0xa6e6e2 (null for a value of another type)
    operator HSCRIPT() const { return m_type == FIELD_HSCRIPT ? static_cast<HSCRIPT>(m_pData) : nullptr; }

    void Free() {
        if (m_flags & 1) {
            CValueAllocator::Free(m_pData);
            m_flags &= ~1;
        }
    }
    void Clear() {
        Free();
        m_u64 = 0;
        m_type = 0;
    }
    // src: server.dll:0xa35d0 / client.dll twin (formats any value as text; false and an empty buffer for a void value
    //      or a type without a conversion: str "No conversion from %s to string at the moment!\n"; the stack
    //      annotation formatter 0xb351d0 tests the result). guess: name.
    bool ToString(char* pszBuf, int nBufSize) const;
    // src: public Source 2 SDK public/variant.h; client.dll:0xa688a0 (the static buffer is 0x1130a70)
    const char* ToString() const {
        if (m_type == FIELD_CSTRING)
            return m_pszString;
        if (m_type == FIELD_STRING)
            return m_pszString ? m_pszString : "";
        static char s_szBuf[512];
        ToString(s_szBuf, sizeof(s_szBuf));
        return s_szBuf;
    }
    // Copies this value into pDest; strings, vectors and angles get memory of their own.
    // src: public Source 2 SDK public/variant.h; server.dll:0xa3130, client.dll:0x255250. The body stands in variant_impl.h.
    bool AssignTo(CVariantBase* pDest) const;

    // src: public Source 2 SDK public/variant.h (the copying form)
    void CopyData(const char* pszSource) {
        Clear();
        m_type = FIELD_CSTRING;
        if (pszSource) {
            int nLength = static_cast<int>(strlen(pszSource)) + 1;
            m_pData = CValueAllocator::Allocate(nLength);
            memcpy(m_pData, pszSource, nLength);
            m_flags |= 1;
        }
    }
    template <typename T>
    void CopyData(const T& source, fieldtype_t type) {
        Clear();
        m_type = type;
        m_pData = CValueAllocator::Allocate(sizeof(T));
        *static_cast<T*>(m_pData) = source;
        m_flags |= 1;
    }

    // src: public Source 2 SDK public/variant.h (Free, type, payload); client.dll:0xa6b647
    void SetCString(const char* pszValue) { // guess: name
        Free();
        m_type = FIELD_CSTRING;
        m_pszString = pszValue;
    }
    void SetFloat(float flValue) {
        Clear();
        m_flValue = flValue;
        m_type = FIELD_FLOAT32;
    }

    union {
        float m_flValue;
        double m_dValue;
        int32_t m_nValue;
        uint32_t m_uValue;
        int64_t m_nValue64;
        bool m_bValue;
        char m_cValue;
        uint32_t m_clrValue;      // four colour bytes, red in the low byte (ToString prints them "%d %d %d %d")
        const float* m_pflValues; // vector / angle / quaternion payloads: pointer to 2..4 floats (ToString)
        const char* m_pszString; // src: public SDK variant.h m_pszString
        void* m_pData;
        uint64_t m_u64;
    };
    int16_t m_type;   // +0x08 (a fieldtype_t value in a SIGNED 16-bit member: ToString 0xa35d0 switches on `movsx rdx, word ptr [rcx+8]`)
    uint16_t m_flags; // +0x0a
};
static_assert(sizeof(CVariantBase<>) == 0x10, "CVariantBase size");

// src: public Source 2 SDK public/variant.h
typedef CVariantBase<> CVariant;

// Argument of an input handler declared in the classic form `void InputX(inputdata_t& inputdata)` (the handlers a
// class data description names): activator, caller, the value BY VALUE and the output id. Every such handler reads the
// field type at +0x18 and the payload at +0x10 of its argument (server.dll:0x7de150, 0x7060e0).
// src: public Source 2 SDK public/datamap.h `struct inputdata_t`; member names Source SDK 2013 game/server/variant_t.h.
struct inputdata_t {
    CEntityInstance* pActivator; // +0x00
    CEntityInstance* pCaller;    // +0x08
    CVariant value;              // +0x10
    int32_t nOutputID;           // +0x20
};
static_assert(offsetof(inputdata_t, value) == 0x10, "inputdata_t::value");
static_assert(sizeof(inputdata_t) == 0x28, "inputdata_t size");
