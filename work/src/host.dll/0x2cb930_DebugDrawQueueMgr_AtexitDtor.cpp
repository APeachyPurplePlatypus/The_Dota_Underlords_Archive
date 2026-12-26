// src: RTTI CDebugDrawQueueMgr (vtable host.dll:0x33d618) : CGameAppSystem<IDebugDrawQueueMgr, 0>
//   atexit destructor of the global object   host.dll:0x2cb930 (233 B, object 0x39a410): the callback vector, then the
//   schema registration vector of CTier1AppSystem.
// Recipe: area tier1 (.text$yd atexit destructor).

#include "../../include/source2/appframework/tier_app_systems.h"

// Two pointers per entry (AddCallback host.dll:0x1e57c0 copies both, RemoveCallback 0x1e58c0 compares both).
struct DebugDrawCallback_t {
    void* m_pObject;
    void* m_pCallback;
};

// The interface has no destructor of its own: the shipped atexit destructor stores no interface vtable.
class IDebugDrawQueueMgr : public IAppSystem {
public:
    virtual void AddCallback(const DebugDrawCallback_t& callback) = 0;    // slot 11, host.dll:0x1e57c0
    virtual void RemoveCallback(const DebugDrawCallback_t& callback) = 0; // slot 12, host.dll:0x1e58c0
    virtual void InvokeCallbacks(void* pContext) = 0;                     // slot 13, host.dll:0x1e5940, guess: name
};

class CDebugDrawQueueMgr : public CGameAppSystem<IDebugDrawQueueMgr> {
public:
    virtual void AddCallback(const DebugDrawCallback_t& callback);
    virtual void RemoveCallback(const DebugDrawCallback_t& callback);
    virtual void InvokeCallbacks(void* pContext);

private:
    CUtlVector<DebugDrawCallback_t> m_vecCallbacks; // +0x28
};
static_assert(sizeof(CDebugDrawQueueMgr) == 0x40, "CDebugDrawQueueMgr size (next object at host.dll:0x39a450)");

static CDebugDrawQueueMgr g_DebugDrawQueueMgr; // guess: name
