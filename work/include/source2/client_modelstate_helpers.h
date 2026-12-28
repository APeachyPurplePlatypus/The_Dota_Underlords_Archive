#pragma once
// src: disasm client.dll:0x7708d0 (CModelState::skeletonMeshGroupMaskChanged), 0x7709b0, 0x262c50.

#include <stdint.h>

class CModelState;
class C_BaseEntity;

extern void ModelState_UpdateModelInfo(CModelState* pState);                       // src: client.dll:0x7709b0
extern void ClientEntity_AddToInterpolationList(C_BaseEntity* pEntity, int32_t nFlags); // src: client.dll:0x262c50
