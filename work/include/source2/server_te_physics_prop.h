#pragma once

#include "source2/server_te_beam_points.h"
#include "te_physics_prop.h"

// src: server.dll:0xa67348 registers TE_PhysicsPropId (423), cached at 0xa6735a.
extern INetworkMessageInternal* g_pPhysicsPropEvent; // server.dll:0x12be128

// src: guess - slot 25 copies a model binding without changing its reference count.
struct ResourceBinding_t;
template<class T>
class CWeakHandle {
public:
    CWeakHandle(const CWeakHandle& other) : m_pBinding(other.m_pBinding) {}
    ResourceBinding_t* m_pBinding;
};

class IResourceSystem {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    // src: guess - server.dll:0xa66193 resolves the model binding into field 8.
    virtual uint64_t* GetResourceId(uint64_t* id, ResourceBinding_t* binding);
};

extern IResourceSystem* g_pResourceSystem; // server.dll:0x1254360
