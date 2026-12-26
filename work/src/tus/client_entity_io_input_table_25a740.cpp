// client.dll:0x25a740 (497 B, 3 chunks): appends datamap input entries (keyfields and input handlers) to CEntityClass::m_pInputs.
// src: disasm client.dll:0x25a740 (sibling of server.dll:0x3a4520; references CallEntityInput client.dll:0x25a460 and
//      SetEntityInputField client.dll:0x25a5c0); guess: function and local helper names.
#include <string.h>
#include "source2/client_entities.h"
#include "source2/entity_class_init.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utldelegate.h"

typedef void (C_BaseEntity::*inputfunc_t)(inputdata_t&);

// src: public Source 2 SDK public/datamap.h; client C_BaseEntity uses MI 16-byte member function pointers at +0x30.
struct typedescription_t {
    uint8_t m_FieldType;             // +0x00
    const char* m_pszFieldName;      // +0x08
    int32_t m_nRawOffset;            // +0x10
    uint16_t m_nFieldSize;           // +0x14
    int32_t m_nFlags;                // +0x18
    const char* m_pszExternalName;   // +0x20
    void* m_pSaveRestoreOps;         // +0x28
    inputfunc_t m_pInputFunc;        // +0x30
};
static_assert(offsetof(typedescription_t, m_nRawOffset) == 0x10, "typedescription_t::m_nRawOffset");
static_assert(offsetof(typedescription_t, m_nFlags) == 0x18, "typedescription_t::m_nFlags");
static_assert(offsetof(typedescription_t, m_pszExternalName) == 0x20, "typedescription_t::m_pszExternalName");
static_assert(offsetof(typedescription_t, m_pInputFunc) == 0x30, "typedescription_t::m_pInputFunc");
static_assert(sizeof(inputfunc_t) == 0x10, "inputfunc_t size");

namespace EntityClassInit {

// src: public Source 2 SDK tier1/utldelegateimpl.h CUtlAbstractDelegate::clear; local subclass avoids touching shared header.
struct EntInputDelegate : public utldelegate::ClosurePtr<void (utldelegate::GenericClass::*)()> {
    void clear() {
        m_pthis = nullptr;
        m_pFunction = nullptr;
    }
    void CopyFrom(const utldelegate::ClosurePtr<void (utldelegate::GenericClass::*)()>& other) {
        m_pthis = other.GetClosureThis();
        m_pFunction = other.GetClosureMemPtr();
    }
};

// src: entity_class_inputs.h layout (0x30 B); default ctor matches client.dll:0x25a7a0..0x25a7be.
struct EntInput_t {
    typedef void (*Invoker_t)(const CUtlAbstractDelegate*, CEntityInstance*, void*, CEntityInstance*, int, void*,
                              const CVariant*);

    EntInput_t() {
        m_pszName = nullptr;
        m_nFlags = 0;
        m_pDescription = nullptr;
        m_pfnInvoke = nullptr;
        m_Delegate.clear();
    }

    const char* m_pszName;       // +0x00
    int32_t m_nFlags;            // +0x08
    void* m_pDescription;        // +0x10
    EntInputDelegate m_Delegate; // +0x18
    Invoker_t m_pfnInvoke;       // +0x28
};
static_assert(sizeof(EntInput_t) == 0x30, "EntInput_t size");

} // namespace EntityClassInit

// src: disasm client.dll:0x25a858..0x25a884 (16 B handler descriptor passed as pDescription to CallEntityInput).
struct EntityInputHandler_t {
    const char* m_pszName;
    uint8_t m_nFieldType;
};
static_assert(sizeof(EntityInputHandler_t) == 0x10, "EntityInputHandler_t size");

void CallEntityInput(const CUtlAbstractDelegate* pDelegate, CEntityInstance* pActivator, void* pContext,
                     CEntityInstance* pEntity, int nOutputID, void* pDescription, const CVariant* pValue); // src: client.dll:0x25a460
void SetEntityInputField(const CUtlAbstractDelegate* pDelegate, CEntityInstance* pActivator, void* pContext,
                         CEntityInstance* pEntity, int nOutputID, void* pDescription, const CVariant* pValue); // src: client.dll:0x25a5c0

enum {
    FTYPEDESC_KEY = 0x0004,
    FTYPEDESC_INPUT = 0x0008,
    FTYPEDESC_VIEW_NEVER = 0x4000,
    FTYPEDESC_INPUT_REGISTERED = 0x400000,
};

// src: guess - binds a datamap input handler function into an EntInput_t entry
static inline void InitInputFromFunc(EntityClassInit::EntInput_t* pEntry, const char* pszName, uint8_t nFieldType,
                                     inputfunc_t pfnInput) {
    EntityInputHandler_t* pHandler = new EntityInputHandler_t;
    pHandler->m_pszName = pszName;
    pHandler->m_nFieldType = nFieldType;
    pEntry->m_pDescription = pHandler;
    pEntry->m_pszName = pszName;
    pEntry->m_nFlags = 0;
    utldelegate::ClosurePtr<void (utldelegate::GenericClass::*)()> tmp;
    tmp.bindmemfunc(static_cast<C_BaseEntity*>(nullptr), pfnInput);
    pEntry->m_Delegate.CopyFrom(tmp);
    pEntry->m_pfnInvoke = &CallEntityInput;
}

// src: guess - appends collected datamap input descriptors to CEntityClass::m_pInputs
void AppendDataMapInputs(CEntityClass* pEntityClass, CUtlVector<typedescription_t*>& inputs, int nBaseOffset) {
    EntityClassInit::EntInput_t* pNewInputs =
        new EntityClassInit::EntInput_t[inputs.Count() + pEntityClass->m_nInputCount];
    memcpy(pNewInputs, pEntityClass->m_pInputs, pEntityClass->m_nInputCount * sizeof(EntityClassInit::EntInput_t));

    for (int i = 0; i < inputs.Count(); ++i) {
        EntityClassInit::EntInput_t* pEntry = &pNewInputs[pEntityClass->m_nInputCount + i];
        typedescription_t* pDesc = inputs[i];
        if (pDesc->m_nFlags & FTYPEDESC_KEY) {
            void* pPacked = reinterpret_cast<void*>(
                (static_cast<intptr_t>(pDesc->m_nRawOffset + nBaseOffset) << 8) | pDesc->m_FieldType);
            pEntry->m_pszName = pDesc->m_pszExternalName;
            pEntry->m_nFlags = 0;
            pEntry->m_pDescription = pPacked;
            pEntry->m_pfnInvoke = &SetEntityInputField;
        } else {
            InitInputFromFunc(pEntry, pDesc->m_pszExternalName, pDesc->m_FieldType, pDesc->m_pInputFunc);
        }
        inputs[i]->m_nFlags &= ~FTYPEDESC_INPUT;
        inputs[i]->m_nFlags |= FTYPEDESC_INPUT_REGISTERED;
        inputs[i]->m_nFlags |= FTYPEDESC_VIEW_NEVER;
    }

    pEntityClass->m_nInputCount += inputs.Count();
    pEntityClass->m_pInputs = pNewInputs;
}
