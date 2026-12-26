// src: schema (work/schemas/server.dll.json: members, sizes, bases); disasm server.dll at the addresses below.
// The scalar deleting destructors of eight server entity classes (52 B each). They come out of line with the vtable, which the schema class operations of each class
// (the instances at the end) refer to. Six classes have no destructor of their own and call CBaseEntity::~CBaseEntity (server.dll:0x7d01c0).
#include "include/w176_math_counter.h"
#include "include/CPointPush.h"
#include "source2/logic_measure_movement.h"
#include "source2/server_env_screen_overlay.h"

class CEnvClock : public CBaseEntity {
public:
    const char* m_iszHourHandName;   // +0x440
    const char* m_iszMinuteHandName; // +0x448
    const char* m_iszSecondHandName; // +0x450
    int32_t m_nTimeZone;             // +0x458
    bool m_bUseLocalTime;            // +0x45c
    CBaseHandle m_hHourHand;         // +0x460
    CBaseHandle m_hMinuteHand;       // +0x464
    CBaseHandle m_hSecondHand;       // +0x468
    float m_flStartGameTime;         // +0x46c
    float m_flStartClockSeconds;     // +0x470
};
static_assert(sizeof(CEnvClock) == 0x478, "CEnvClock size");

class CAI_ChangeHintGroup : public CBaseEntity {
public:
    int32_t m_iSearchType;         // +0x440
    const char* m_strSearchName;   // +0x448
    const char* m_strNewHintGroup; // +0x450
    float m_flRadius;              // +0x458
    bool m_bHintGroupNavLimiting;  // +0x45c
};
static_assert(sizeof(CAI_ChangeHintGroup) == 0x460, "CAI_ChangeHintGroup size");

class CEnvPlayerSurfaceTrigger : public CPointEntity {
public:
    ~CEnvPlayerSurfaceTrigger() override; // src: server.dll:0x8238a0

    int32_t m_iTargetGameMaterial;                // +0x440
    int32_t m_iCurrentGameMaterial;               // +0x444
    bool m_bDisabled;                             // +0x448
    CEntityIOOutput m_OnSurfaceChangedToTarget;   // +0x450
    CEntityIOOutput m_OnSurfaceChangedFromTarget; // +0x478
};
static_assert(sizeof(CEnvPlayerSurfaceTrigger) == 0x4a0, "CEnvPlayerSurfaceTrigger size");

class CSoundOpvarSetEntity : public CBaseEntity {
public:
    int32_t m_nGUID;                // +0x440
    const char* m_iszStackName;     // +0x448
    const char* m_iszOperatorName;  // +0x450
    const char* m_iszOpvarName;     // +0x458
    int32_t m_nOpvarType;           // +0x460
    int32_t m_nOpvarIndex;          // +0x464
    float m_flOpvarValue;           // +0x468
    const char* m_OpvarValueString; // +0x470
    bool m_bSetOnSpawn;             // +0x478
    double m_flUnk480;              // +0x480 guess: type
};
static_assert(sizeof(CSoundOpvarSetEntity) == 0x488, "CSoundOpvarSetEntity size");

template <class T>
void* SchemaEntityClassOps(int nOp, T* pEntity) { // guess: name
    switch (nOp) {
    case 2:
        return new T;
    case 3:
        delete pEntity;
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pEntity) T;
    case 5:
        pEntity->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return pEntity->Schema_DynamicBinding();
    }
    return nullptr;
}

template void* SchemaEntityClassOps<CEnvClock>(int, CEnvClock*); // server.dll:0x3b0a80; deleting destructor server.dll:0x3b0040
template void* SchemaEntityClassOps<CAI_ChangeHintGroup>(int, CAI_ChangeHintGroup*); // server.dll:0x987c80; deleting destructor server.dll:0x3bfbd0
template void* SchemaEntityClassOps<CLogicMeasureMovement>(int, CLogicMeasureMovement*); // server.dll:0x879250; deleting destructor server.dll:0x3c97e0
template void* SchemaEntityClassOps<CEnvPlayerSurfaceTrigger>(int, CEnvPlayerSurfaceTrigger*); // server.dll:0x4395c0; deleting destructor server.dll:0x4396a0
template void* SchemaEntityClassOps<CEnvScreenOverlay>(int, CEnvScreenOverlay*); // server.dll:0x828bc0; deleting destructor server.dll:0x828310
template void* SchemaEntityClassOps<CMathCounter>(int, CMathCounter*); // server.dll:0x88a110; deleting destructor server.dll:0x88a250
template void* SchemaEntityClassOps<CPointPush>(int, CPointPush*); // server.dll:0x8d8600; deleting destructor server.dll:0x8d86d0
template void* SchemaEntityClassOps<CSoundOpvarSetEntity>(int, CSoundOpvarSetEntity*); // server.dll:0x94d2b0; deleting destructor server.dll:0x94d3a0
