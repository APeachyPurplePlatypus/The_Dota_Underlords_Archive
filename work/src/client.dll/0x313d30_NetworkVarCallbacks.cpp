// src: str "OnCellChanged", "CNetworkOriginCellCoordQuantizedVector", "CNetworkOriginQuantizedVector",
//      "CNetworkVelocityVector", "CNetworkViewOffsetVector", "OnNetVarChanged", "CAnimGraphNetworkedVariables"
//      (client.dll:0x313d30, 0x314090, 0x3143f0, 0x314520, 0x97b330)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

typedef void (*FieldChangedCallbackFn)();

struct FieldChangedCallbackDesc {
    void* m_pReserved;            // +0x00
    FieldChangedCallbackFn m_pFn; // +0x08
};
static_assert(sizeof(FieldChangedCallbackDesc) == 0x10, "FieldChangedCallbackDesc size");

class CNetworkVarChangeSystem {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void RegisterCallback(const char* pName, const char* pClassName, int nKind, FieldChangedCallbackDesc desc, int nFlags, int nPriority) = 0; // slot 23 (+0xb8)
};

extern CNetworkVarChangeSystem* g_pNetworkVarChangeSystem; // src: client.dll:0x111bdf0

extern void OnCellChanged_OriginCellCoord(); // src: client.dll:0x7a2470
extern void OnOriginOrVelocityChanged();     // src: client.dll:0x314590
extern void OnAnimGraphNetVarChanged();      // src: client.dll:0x2a8b40

void Register_CNetworkOriginCellCoordQuantizedVector(int nPhase) {
    if (nPhase == 1) {
        g_pNetworkVarChangeSystem->RegisterCallback("OnCellChanged", "CNetworkOriginCellCoordQuantizedVector", 3, { nullptr, &OnCellChanged_OriginCellCoord }, 1, 0x7FFFFFFF);
    }
}

void Register_CNetworkOriginQuantizedVector(int nPhase) {
    if (nPhase == 1) {
        g_pNetworkVarChangeSystem->RegisterCallback("CNetworkOriginQuantizedVector", "CNetworkOriginQuantizedVector", 3, { nullptr, &OnOriginOrVelocityChanged }, 1, 0x7FFFFFFF);
    }
}

void Register_CNetworkVelocityVector(int nPhase) {
    if (nPhase == 1) {
        g_pNetworkVarChangeSystem->RegisterCallback("CNetworkVelocityVector", "CNetworkVelocityVector", 3, { nullptr, &OnOriginOrVelocityChanged }, 1, 0x7FFFFFFF);
    }
}

void Register_CNetworkViewOffsetVector(int nPhase) {
    if (nPhase == 1) {
        g_pNetworkVarChangeSystem->RegisterCallback("CNetworkViewOffsetVector", "CNetworkViewOffsetVector", 3, { nullptr, &OnOriginOrVelocityChanged }, 1, 0x7FFFFFFF);
    }
}

void Register_CAnimGraphNetworkedVariables(int nPhase) {
    if (nPhase == 1) {
        g_pNetworkVarChangeSystem->RegisterCallback("OnNetVarChanged", "CAnimGraphNetworkedVariables", 3, { nullptr, &OnAnimGraphNetVarChanged }, 0, -2147483647 - 1);
    }
}