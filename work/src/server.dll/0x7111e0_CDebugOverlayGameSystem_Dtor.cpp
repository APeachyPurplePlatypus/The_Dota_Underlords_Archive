// src: RTTI (.?AVCDebugOverlayGameSystem@@, .?AVIGameSystem@@, .?AVIDebugVisualizer@@, server.dll:0x7111e0, 54 B)
#include <cstdint>

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_pNextSystem;
};

class IDebugVisualizer {
public:
    virtual ~IDebugVisualizer() {}
};

class CDebugOverlayGameSystem : public IGameSystem, public IDebugVisualizer {
public:
    virtual ~CDebugOverlayGameSystem();

    uint64_t m_aOverlayFields[6];
};
static_assert(sizeof(CDebugOverlayGameSystem) == 0x48, "size");

CDebugOverlayGameSystem::~CDebugOverlayGameSystem() {}

CDebugOverlayGameSystem* MakeDebugOverlayGameSystem_7111e0() {
    return new CDebugOverlayGameSystem();
}
