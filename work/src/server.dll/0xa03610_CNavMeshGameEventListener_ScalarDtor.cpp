// src: RTTI (.?AVCNavMeshGameEventListener@@ in server.dll, scalar deleting destructor; 0xfabe48 secondary vtable);
//      reuses work/include/source2/gameeventlistener.h read-only.
// Reconstructed Source 2 server CNavMeshGameEventListener scalar deleting destructor (server.dll:0xa03610, 110 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "../../include/source2/gameeventlistener.h"

class INavMeshGameEventListener {
public:
    virtual void OnNavMeshListenerEvent() = 0;
};

class CNavMeshGameEventListener
    : public CGameEventListener
    , public INavMeshGameEventListener {
public:
    CNavMeshGameEventListener() {}
    ~CNavMeshGameEventListener() override {}
    void FireGameEvent(IGameEvent* event) override {}
    void OnNavMeshListenerEvent() override {}

    void* m_pOwner; // +0x18
};
static_assert(sizeof(CNavMeshGameEventListener) == 0x20, "CNavMeshGameEventListener size");

void CNavMeshGameEventListener_EmitDtor() {
    CNavMeshGameEventListener listener;
    (void)listener;
}
