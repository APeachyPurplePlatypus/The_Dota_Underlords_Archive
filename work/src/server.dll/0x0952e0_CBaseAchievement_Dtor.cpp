// src: RTTI CBaseAchievement, primary vtable slot 0 in server.dll.
// CGameEventListener handles unregistration during base destruction.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_base_achievement.h"

void operator delete(void* memory, size_t size) noexcept;

// Instantiate the class so MSVC emits its vtable and scalar deleting destructor.
namespace AchievementFactory {
template <typename T>
T* CreateAchievement() {
    return new T;
}

template CBaseAchievement* CreateAchievement<CBaseAchievement>();
}
