#pragma once
// src: RTTI (.?AVCViewAngleAnimation@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json CViewAngleAnimation, sizeof 1296, 5 fields)
// Canonical Source 2 CViewAngleAnimation header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;
class CViewAngleKeyFrame;

struct CViewAngleThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CViewAngleThinkList g_ViewAngleThinkList; // src: client.dll:0x10bda30

extern void ViewAngle_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540
extern void ViewAngle_ClientThinkThunk();                                                // src: client.dll:0x08fbfc

class CViewAngleAnimation : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    float m_flAnimStartTime;                    // +0x04d8 (1240)
    bool m_bFinished;                           // +0x04dc (1244)
    CUtlVector<CViewAngleKeyFrame*> m_KeyFrames; // +0x04e0 (1248): registered as CUtlVector of pointers to CViewAngleKeyFrame (class ops 0x312ec0)
    QAngle m_vecBaseAngles;                     // +0x04f8 (1272)
    int32_t m_iFlags;                           // +0x0504 (1284)
    void (*m_pCompleteCallback)();              // +0x0508 guess: public SDK c_viewangleanimation.h ViewAnimCompleteCallback (not a schema field)

    void OnSpawn(CEntityKeyValues* pKV); // src: client.dll:0x8a9f20
};
static_assert(offsetof(CViewAngleAnimation, m_flAnimStartTime) == 0x4d8, "CViewAngleAnimation::m_flAnimStartTime");
static_assert(offsetof(CViewAngleAnimation, m_bFinished) == 0x4dc, "CViewAngleAnimation::m_bFinished");
static_assert(offsetof(CViewAngleAnimation, m_KeyFrames) == 0x4e0, "CViewAngleAnimation::m_KeyFrames");
static_assert(offsetof(CViewAngleAnimation, m_iFlags) == 0x504, "CViewAngleAnimation::m_iFlags");
static_assert(sizeof(CViewAngleAnimation) == 1296, "CViewAngleAnimation size");
