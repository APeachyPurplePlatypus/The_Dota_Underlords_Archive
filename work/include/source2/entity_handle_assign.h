#pragma once
// src: public Source SDK 2013 basehandle.h (CBaseHandle::Set) and ehandle.h (CHandle<T>::Set, operator=). SetHandleFromEntity of entity_handle_set.h is the older
//      form with another branch order. In a header of its own:
//      an inline body in tier1_containers.h could change the code of sources that never assign a handle this way.
#include "entity_common.h"

inline const CBaseHandle& CBaseHandle::Set(const CEntityInstance* pEntity) {
    if (pEntity) {
        *this = pEntity->GetRefEHandle();
    } else {
        m_Index = INVALID_EHANDLE_INDEX;
    }
    return *this;
}

template <typename T>
inline void CHandle<T>::Set(const T* pVal) {
    CBaseHandle::Set(reinterpret_cast<const CEntityInstance*>(pVal));
}

template <typename T>
inline CHandle<T>& CHandle<T>::operator=(const T* pVal) {
    Set(pVal);
    return *this;
}
