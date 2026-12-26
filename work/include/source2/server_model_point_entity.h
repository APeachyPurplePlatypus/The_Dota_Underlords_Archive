#pragma once
// src: RTTI (.?AVCModelPointEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CModelPointEntity 0x638 [0 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CModelPointEntity base header.

#include "server_entities.h"

class CModelPointEntity : public CBaseModelEntity {};
static_assert(sizeof(CModelPointEntity) == 0x638, "CModelPointEntity size");
