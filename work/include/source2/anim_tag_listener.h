#pragma once
// src: client.dll RTTI IAnimTagListener vftable 0xd055e8, derived 0xd02ec0
// (deleting destructor, OnAnimTag). Shared reference layout from 0x5e3f60 and 0x0870f0.
// guess: names of reference object and owner.
#include <intrin.h>
#include <cstddef>
#include <stdint.h>

class IAnimTag;

class IAnimTagListener {
public:
    virtual ~IAnimTagListener() {}
    virtual void OnAnimTag(IAnimTag* pTag, void* pArg) = 0;
};
static_assert(sizeof(IAnimTagListener) == 0x08, "IAnimTagListener size");

struct AnimTagRefObj {
    virtual ~AnimTagRefObj() = 0;
    long m_nRefCount; // +0x08
    long Release() {
        long r = _InterlockedExchangeAdd(&m_nRefCount, -1) - 1;
        if (r == 0) {
            delete this;
        }
        return r;
    }
};

struct AnimTagRefPtr {
    AnimTagRefObj* m_pObj;
    AnimTagRefPtr() = default;
    AnimTagRefPtr(AnimTagRefPtr&& other) : m_pObj(other.m_pObj) { other.m_pObj = nullptr; }
    AnimTagRefPtr& operator=(AnimTagRefPtr&& other) {
        AnimTagRefObj* pObj = other.m_pObj;
        if (m_pObj)
            m_pObj->Release();
        m_pObj = pObj;
        other.m_pObj = nullptr;
        return *this;
    }
    AnimTagRefPtr& operator=(std::nullptr_t) {
        if (m_pObj) {
            m_pObj->Release();
            m_pObj = nullptr;
        }
        return *this;
    }
    ~AnimTagRefPtr() {
        if (m_pObj) {
            m_pObj->Release();
        }
    }
};
