#pragma once
// src: public/tier1/smartptr.h (Source SDK 2013)
#include <stddef.h>

class CRefCountAccessor {
public:
    template <class T>
    static void AddRef(T* pObj) { pObj->AddRef(); }

    template <class T>
    static void Release(T* pObj) { pObj->Release(); }
};

template <typename T, class RefCountAccessor = CRefCountAccessor>
class CSmartPtr {
public:
    CSmartPtr() { m_pObj = NULL; }
    CSmartPtr(T* pObj) { m_pObj = NULL; *this = pObj; }
    CSmartPtr(const CSmartPtr<T, RefCountAccessor>& other) { m_pObj = NULL; *this = other; }
    ~CSmartPtr() {
        if (m_pObj)
            RefCountAccessor::Release(m_pObj);
    }

    T* operator=(T* pObj) {
        if (pObj == m_pObj)
            return pObj;
        if (pObj)
            RefCountAccessor::AddRef(pObj);
        if (m_pObj)
            RefCountAccessor::Release(m_pObj);
        m_pObj = pObj;
        return pObj;
    }
    void operator=(const CSmartPtr<T, RefCountAccessor>& other) { *this = other.m_pObj; }

    T* operator->() { return m_pObj; }
    const T* operator->() const { return m_pObj; }
    bool IsValid() const { return m_pObj != NULL; }
    T* GetObject() const { return m_pObj; }

private:
    T* m_pObj;
};
