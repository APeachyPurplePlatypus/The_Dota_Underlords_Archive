#pragma once
#include "tier0_memalloc.h"

// src: RTTI CToolObjectFactory<T>. Create follows the existing tool factories
// at client.dll 0x27f1a0. The entity argument is opaque to the factory.
class IToolObject {
public:
    virtual ~IToolObject();
    explicit IToolObject(void* pEntity) : m_pEntity(pEntity) {}

protected:
    IToolObject() = default;
    void* m_pEntity;
};

class IToolObjectFactory {
public:
    virtual IToolObject* Create(void* pEntity) = 0;
};

template <class T>
class CToolObjectFactory : public IToolObjectFactory {
public:
    IToolObject* Create(void* pEntity) override {
        return new T(pEntity);
    }
};
