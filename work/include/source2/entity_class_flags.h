#pragma once
// Entity class flag registrations: the dynamic initialisers that OR a flag into a class's CEntityClass::m_nFlags
// (server.dll:0x053780 CFogController 0x10, 0x053e70 CInfoWorldLayer 0x80, 0x052ea0 0x2, ...; 27 in server.dll, the
// client.dll ones next to the class registrations). Each one counts itself in the entity global-initialiser counter
// that CEntitySystem::DestroyEntitySystem tests ("Entity global initializers did not run"), calls the class getter,
// ORs the flag and stores `true` in its own byte.
// Owner: ut3 (work/notes/shared-header-changes.md; REQUEST to ec2 to fold this into entity_class_init.h).
#include "entity_class_init.h"

// guess: name (same global as in work/src/client.dll/0xa52130_CEntitySystem_DestroyAndQueue.cpp;
// server.dll:0x1253810, client.dll:0x111afb0).
extern int g_nEntityGlobalInitializersRun;

namespace EntityClassInit {

// guess: name and shape (an inline registration helper taking the class getter; the shipped initialisers increment the
// counter BEFORE calling the getter, so the getter is called inside the helper, not evaluated as an argument).
inline bool AddEntityClassFlags(CEntityClass* (*pfnGetEntityClass)(), int nFlags) {
    ++g_nEntityGlobalInitializersRun;
    pfnGetEntityClass()->m_nFlags |= nFlags;
    return true;
}

// guess: name and shape. The world registration (server.dll:0x64f50, client.dll:0x3edc0) also stores the handle its
// entity must get (m_requiredEHandle, read with FENTCLASS_FORCE_EHANDLE).
inline bool AddEntityClassForcedHandle(CEntityClass* (*pfnGetEntityClass)(), int nFlags, uint32_t nHandle) {
    ++g_nEntityGlobalInitializersRun;
    CEntityClass* pClass = pfnGetEntityClass();
    pClass->m_nFlags |= nFlags | FENTCLASS_FORCE_EHANDLE;
    pClass->m_requiredEHandle = CEntityHandle(nHandle);
    return true;
}

// The world: entity index 0, serial number 1.
constexpr uint32_t WORLD_ENTITY_HANDLE = 1u << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS;

} // namespace EntityClassInit

// guess: macro and variable names; the flag values are the shipped constants (their meaning is not evidenced).
#define ENTITY_CLASS_FLAGS(className, nFlags) \
    bool g_bEntityClassFlags_##className = AddEntityClassFlags(&GetEntityClass_##className, nFlags)
#define ENTITY_CLASS_FORCED_HANDLE(className, nFlags, nHandle) \
    bool g_bEntityClassFlags_##className = AddEntityClassForcedHandle(&GetEntityClass_##className, nFlags, nHandle)
