// src: RTTI (.?AVCFogSystem@@, .?AVIGameSystem@@, server.dll:0x3d5c70, 50 B)
#include <cstdint>

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_pField08;
    uint32_t m_nField10;
    int32_t m_nHandle;
};

class CFogSystem : public IGameSystem {
public:
    virtual ~CFogSystem() override;
};
static_assert(sizeof(CFogSystem) == 0x18, "size");

CFogSystem::~CFogSystem() {
    m_nHandle = -1;
}

CFogSystem* CreateFogSystem_3d5c70() {
    return new CFogSystem();
}
