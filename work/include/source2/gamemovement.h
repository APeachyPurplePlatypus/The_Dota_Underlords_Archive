#pragma once
// src: RTTI .?AVCDCGGameMovement@@ / .?AVCGameMovement@@ / .?AVIGameMovement@@ (client.dll vtable 0xe57da8, server.dll
//      vtable 0xe0a2b0: 85 slots, same order); public Source SDK game/shared/gamemovement.h, igamemovement.h and
//      public/gametrace.h (work/cal/g2/ext/hl2sdk-dota-2023, sdk2013) for names, declaration order and member order.
// Module-independent Source 2 game/shared movement declarations: CMoveData, CGameTrace, IGameMovement, CGameMovement,
// CDCGGameMovement. Do not include this file directly: include client_gamemovement.h or server_gamemovement.h, which
// provide the module's entity classes (CBasePlayer; C_BasePlayer on the client, as the SDK's c_baseplayer.h defines
// it), ConVar and the game-rules view vectors first.
// History: this is worker w182's class (work/src/client.dll/include/w182_gamemovement_shared.h), moved here on
// 2026-11-29 (cl1) and merged with the former 10-slot stand-in of server_gamemovement.h. Slot comments give
// client.dll addresses. Which class owns a function: the macOS build of the same source has a vtable for
// CGameMovement and one for CDCGGameMovement, and the two differ only in the destructor pair (work/cal/g6/
// rtti_mac_{client,server}.json): every other virtual is CGameMovement's.

#include <stddef.h>
#include <stdint.h>

#include <xmmintrin.h>

#include "tier1/utlmap.h" // CUtlMap (CGameMovement::m_mapLastVelocityWarningTime)
#include "mathlib/vector_inlines.h" // VectorAdd / VectorSubtract / VectorCopy / VectorScale / VectorMA / DotProduct ...

// ---- tier0/basetypes.h, mathlib/mathlib.h (public SDK text) ----
#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif
#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

// src: public SDK 2013 mathlib/mathlib.h clamp( float, float, float ), PLATFORM_INTEL form (maxss / minss)
inline float clamp(float val, float minVal, float maxVal)
{
    _mm_store_ss(&val, _mm_min_ss(_mm_max_ss(_mm_load_ss(&val), _mm_load_ss(&minVal)), _mm_load_ss(&maxVal)));
    return val;
}

inline float SimpleSpline(float value)
{
    float valueSquared = value * value;

    // Nice little ease-in, ease-out spline-like curve
    return (3 * valueSquared - 2 * valueSquared * value);
}

// ---- public/coordsize.h ----
#ifndef COORD_RESOLUTION
#define COORD_FRACTIONAL_BITS 5
#define COORD_DENOMINATOR (1 << (COORD_FRACTIONAL_BITS))
#define COORD_RESOLUTION (1.0 / (COORD_DENOMINATOR))
#endif

// ---- public/const.h ----
#ifndef MAX_PLAYERS
#define MAX_PLAYERS 32 // m_flStuckCheckTime[MAX_PLAYERS + 1][2] is 0x108 bytes
#endif

// ---- game/shared/in_buttons.h ----
#ifndef IN_JUMP
#define IN_JUMP (1 << 1)
#endif
#ifndef IN_DUCK
#define IN_DUCK (1 << 2)
#endif

// ---- game/shared/shareddefs.h, gamemovement.h ----
#define TIME_TO_DUCK_MSECS 400
#define TIME_TO_UNDUCK_MSECS 200
#define GAMEMOVEMENT_DUCK_TIME 1000 // ms
#define GAMEMOVEMENT_JUMP_TIME 510  // ms approx - based on the 21 unit height jump
#define GAMEMOVEMENT_JUMP_HEIGHT 21.0f // units

enum WaterLevel { // src: public SDK shareddefs.h
    WL_NotInWater = 0,
    WL_Feet,
    WL_Waist,
    WL_Eyes
};

// ---- mathlib (out-of-line functions from mathlib.lib) ----
float VectorNormalize(Vector& v);                                                    // src: client.dll:0xadd1d0, server.dll:0xb8f280
void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: client.dll:0xad5b70, server.dll:0xb88db0

// ---- tier1 ConVarRef (public/tier1/convar.h): by-name reference to another module's ConVar ----
// src: client.dll:0xbf9740 / server.dll:0xbdb030 ConVarRef(const char*), str "host_timescale" (function-local static in
//      CGameMovement::Accelerate); the destructor runs from the atexit thunk. GetFloat reads the referenced ConVar's
//      m_fValue directly (`mov rax,[ref+8]; movss xmm0,[rax+0x54]`).
class ConVarRef {
public:
    explicit ConVarRef(const char* pName);
    ~ConVarRef();
    float GetFloat() const { return m_pConVarState->m_fValue; }

    void* m_pConVar;        // +0x00 IConVar*
    ConVar* m_pConVarState; // +0x08
};
static_assert(sizeof(ConVarRef) == 0x10, "ConVarRef size");

// ---- CMoveData (game/shared/igamemovement.h) ----
class CMoveData {
public:
    bool m_bFirstRunOfFunctions : 1;   // +0x00
    bool m_bGameCodeMovedPlayer : 1;
    bool m_bNoAirControl : 1;
    CBaseHandle m_nPlayerHandle;       // +0x04
    int m_nImpulseCommand;             // +0x08
    QAngle m_vecViewAngles;            // +0x0c (AirMove 0x859d00 AngleVectors source)
    QAngle m_vecAbsViewAngles;         // +0x18
    uint64_t m_nButtons;               // +0x28
    int m_nOldButtons;                 // +0x30
    float m_flForwardMove;             // +0x34
    float m_flSideMove;                // +0x38
    float m_flUpMove;                  // +0x3c
    float m_flMaxSpeed;                // +0x40
    float m_flClientMaxSpeed;          // +0x44
    Vector m_vecVelocity;              // +0x48
    QAngle m_vecAngles;                // +0x54
    QAngle m_vecOldAngles;             // +0x60
    float m_outStepHeight;             // +0x6c
    Vector m_outWishVel;               // +0x70
    Vector m_outJumpVel;               // +0x7c
    Vector m_vecConstraintCenter;      // +0x88
    float m_flConstraintRadius;        // +0x94
    float m_flConstraintWidth;         // +0x98
    float m_flConstraintSpeedFactor;   // +0x9c
    bool m_bConstraintPastRadius;      // +0xa0 // guess: CS:GO-era member that keeps m_vecAbsOrigin at +0xa4
    Vector m_vecAbsOrigin;             // +0xa4 (CanUnDuckJump 0x860600 trace start)

    void SetAbsOrigin(const Vector& vec) { m_vecAbsOrigin = vec; }
    const Vector& GetAbsOrigin() const { return m_vecAbsOrigin; }
};
static_assert(offsetof(CMoveData, m_vecViewAngles) == 0x0c, "CMoveData::m_vecViewAngles");
static_assert(offsetof(CMoveData, m_nButtons) == 0x28, "CMoveData::m_nButtons");
static_assert(offsetof(CMoveData, m_nOldButtons) == 0x30, "CMoveData::m_nOldButtons");
static_assert(offsetof(CMoveData, m_flForwardMove) == 0x34, "CMoveData::m_flForwardMove");
static_assert(offsetof(CMoveData, m_flMaxSpeed) == 0x40, "CMoveData::m_flMaxSpeed");
static_assert(offsetof(CMoveData, m_vecVelocity) == 0x48, "CMoveData::m_vecVelocity");
static_assert(offsetof(CMoveData, m_vecAbsOrigin) == 0xa4, "CMoveData::m_vecAbsOrigin");

// ---- public/gametrace.h (Source 2) ----
// Member names follow the Source 2 SDK gametrace.h; offsets are this build's, read from
// CGameTrace::Init (client.dll:0xaef360) and from the gamemovement readers named per member.
enum RayType_t : uint8_t {
    RAY_TYPE_LINE = 0,
};

enum CollisionFunctionMask_t {
    FCOLLISION_FUNC_ENABLE_SOLID_CONTACT = (1 << 0),
    FCOLLISION_FUNC_ENABLE_TRACE_QUERY = (1 << 1),
    FCOLLISION_FUNC_ENABLE_TOUCH_EVENT = (1 << 2),
};
#define FCOLLISION_FUNC_DEFAULT (FCOLLISION_FUNC_ENABLE_SOLID_CONTACT | FCOLLISION_FUNC_ENABLE_TRACE_QUERY | FCOLLISION_FUNC_ENABLE_TOUCH_EVENT)

enum Collision_Group_t {
    COLLISION_GROUP_ALWAYS = 0,
    COLLISION_GROUP_PLAYER_MOVEMENT = 11, // TracePlayerBBox callers pass 0xb
};

// Field set of the schema class VPhysicsCollisionAttribute_t without its vtable (no m_nOwnerId in this build).
struct RnCollisionAttr_t {
    RnCollisionAttr_t()
    {
        // Assignment order: the later public SDK text (hl2sdk gametrace.h) assigns m_nEntityId right after
        // m_nInteractsExclude (and has an m_nOwnerId this build lacks). In this build the entity id is stored last:
        // CanUnDuckJump (client.dll:0x860600) orders its three stores qword / 0x07000000 / dword and is reproduced
        // only by this order; StayOnGround, StepMove, FinishUnDuckJump and FixPlayerCrouchStuck are reproduced by
        // both orders. // guess: order (one discriminating function)
        m_nInteractsAs = 0;
        m_nInteractsWith = 0;
        m_nInteractsExclude = 0;
        m_nHierarchyId = 0;
        m_nCollisionGroup = COLLISION_GROUP_ALWAYS;
        m_nCollisionFunctionMask = FCOLLISION_FUNC_DEFAULT;
        m_nEntityId = 0;
    }

    uint64_t m_nInteractsAs;         // +0x00
    uint64_t m_nInteractsWith;       // +0x08
    uint64_t m_nInteractsExclude;    // +0x10
    uint32_t m_nEntityId;            // +0x18
    uint16_t m_nHierarchyId;         // +0x1c
    uint8_t m_nCollisionGroup;       // +0x1e
    uint8_t m_nCollisionFunctionMask; // +0x1f
};
static_assert(sizeof(RnCollisionAttr_t) == 0x20, "RnCollisionAttr_t size");

class CPhysSurfaceProperties;
class CHitBox;
class CEntityInstance;
typedef void* HPhysicsBody;
typedef void* HPhysicsShape;

class ITraceFilter;
class ITraceListData;

class CGameTrace {
public:
    CGameTrace() { Init(); }
    void Init(); // src: client.dll:0xaef360, server.dll:0xb9ca20 (out of line here: builds the static "invalid_hitbox" CHitBox)

    // The world is entity 0 with serial 1. // guess: name of the constant
    enum { WORLD_ENTITY_HANDLE = 0x8000 };
    bool DidHitWorld() const { return m_ShapeAttributes.m_nEntityId == WORLD_ENTITY_HANDLE; } // SetGroundEntity client.dll:0x85e2ba
    bool DidHit() const { return m_flFraction < 1 || m_bStartInSolid; }

    Vector m_vStartPos;                                 // +0x00
    Vector m_vEndPos;                                   // +0x0c (StayOnGround 0x85a060: start = trace.endpos)
    Vector m_vHitPoint;                                 // +0x18 // guess: SDK member, not touched by Init
    Vector m_vHitNormal;                                // +0x24 (CategorizeGroundSurface 0x857cd0 copies it)
    float m_flHitOffset;                                // +0x30
    uint8_t m_nHitFlags[4];                             // +0x34 // guess: 4 byte-copied bytes between m_flHitOffset and m_flFraction (CGameTrace::operator= copies +0x34..+0x37 individually in TryPlayerMove 0x85b6b0)
    float m_flFraction;                                 // +0x38 (Init stores 1.0f)
    uint64_t m_nContents;                               // +0x40 (OnLadder 0x85c0e0 tests CONTENTS_LADDER)
    bool m_bStartInSolid;                               // +0x48 (CanUnDuckJump 0x860600)
    const CPhysSurfaceProperties* m_pSurfaceProperties; // +0x50 (CategorizeGroundSurface)
    CEntityInstance* m_pEnt;                            // +0x58 (SetGroundEntity 0x85e0a0)
    const CHitBox* m_pHitbox;                           // +0x60 (Init stores the static invalid hitbox)
    HPhysicsBody m_hBody;                               // +0x68
    HPhysicsShape m_hShape;                             // +0x70
    RnCollisionAttr_t m_ShapeAttributes;                // +0x78 (constructed inline before Init)
    Vector m_vBodyOrigin;                               // +0x98 // guess: body transform (24 B, not touched by Init)
    Vector m_vBodyAngles;                               // +0xa4 // guess
    int32_t m_nTriangle;                                // +0xb0 (Init stores -1)
    int16_t m_nHitboxBoneIndex;                         // +0xb4 (Init stores -1)
    uint16_t m_eRayType : 8;                            // +0xb6 (CGameTrace::Init zeroes +0xb6..+0xb7 with +0xb4; TryPlayerMove copies +0xb6 as word)
    uint16_t m_bExactHitPoint : 8;                      // +0xb7

private:
    CGameTrace(const CGameTrace& vOther);
};
static_assert(offsetof(CGameTrace, m_vHitNormal) == 0x24, "CGameTrace::m_vHitNormal");
static_assert(offsetof(CGameTrace, m_flFraction) == 0x38, "CGameTrace::m_flFraction");
static_assert(offsetof(CGameTrace, m_nContents) == 0x40, "CGameTrace::m_nContents");
static_assert(offsetof(CGameTrace, m_bStartInSolid) == 0x48, "CGameTrace::m_bStartInSolid");
static_assert(offsetof(CGameTrace, m_pSurfaceProperties) == 0x50, "CGameTrace::m_pSurfaceProperties");
static_assert(offsetof(CGameTrace, m_ShapeAttributes) == 0x78, "CGameTrace::m_ShapeAttributes");
static_assert(offsetof(CGameTrace, m_nTriangle) == 0xb0, "CGameTrace::m_nTriangle");
static_assert(sizeof(CGameTrace) == 0xb8, "CGameTrace size");

typedef CGameTrace trace_t;

// ---- IGameMovement (vtable 0xe58058: dtor + 10 pure slots) ----
class IGameMovement {
public:
    virtual ~IGameMovement() {}
    virtual bool Unk_01() = 0;                                              // 0x074430: returns true
    virtual void Unk_02() = 0;                                              // 0x761e10: player = NULL (folded with slot 4)
    virtual void ProcessMovement(CBasePlayer* pPlayer, CMoveData* pMove) = 0; // 0x858400: str "start %f %f %f"
    virtual void Reset() = 0;                                               // 0x761e10: player = NULL
    virtual void StartTrackPredictionErrors(CBasePlayer* pPlayer) = 0;     // 0x8585d0
    virtual void FinishTrackPredictionErrors(CBasePlayer* pPlayer) = 0;    // 0x858600
    virtual void DiffPrint(const char* fmt, ...) = 0;                       // 0x8576c0: empty varargs body
    virtual const Vector& GetPlayerMins(bool ducked) const = 0;             // 0x761e20
    virtual const Vector& GetPlayerMaxs(bool ducked) const = 0;             // 0x761e80
    virtual const Vector& GetPlayerViewOffset(bool ducked) const = 0;       // 0x857990
};

// ---- CGameMovement (slots 11..84) ----
class CGameMovement : public IGameMovement {
public:
    enum IntervalType_t { GROUND = 0, STUCK, LADDER, LADDER_WEDGE }; // four cases in GetCheckInterval 0x8577a0

    // IGameMovement (slots 1..10; slot 0 is the destructor)
    virtual bool Unk_01();                                                    //  1 0x074430: returns true
    virtual void Unk_02();                                                    //  2 0x761e10: player = NULL (folded with Reset)
    virtual void ProcessMovement(CBasePlayer* pPlayer, CMoveData* pMove);     //  3 0x858400
    virtual void Reset();                                                     //  4 0x761e10
    virtual void StartTrackPredictionErrors(CBasePlayer* pPlayer);            //  5 0x8585d0
    virtual void FinishTrackPredictionErrors(CBasePlayer* pPlayer);           //  6 0x858600
    virtual void DiffPrint(const char* fmt, ...);                             //  7 0x8576c0
    virtual const Vector& GetPlayerMins(bool ducked) const;                   //  8 0x761e20
    virtual const Vector& GetPlayerMaxs(bool ducked) const;                   //  9 0x761e80
    virtual const Vector& GetPlayerViewOffset(bool ducked) const;             // 10 0x857990

    virtual const Vector& GetPlayerMins() const;                              // 11 0x857830
    virtual const Vector& GetPlayerMaxs() const;                              // 12 0x8578e0
    virtual float GetStandableNormalZ() const;                                // 13 0x857790: returns 0.707f; StayOnGround 0x85a060 compares trace.plane.normal.z with it (SDK constant 0.7) // guess: name
    virtual void TracePlayerBBox(const Vector& start, const Vector& end, uint64_t fMask, int collisionGroup, trace_t& pm); // 14 0x761f30 (64-bit mask: StepMove 0x859610 passes it with `mov r9,rax`)
    virtual uint64_t PlayerSolidMask(bool brushOnly = false);                 // 15 0x761f10: returns 0x83011
    virtual void PlayerMove();                                                // 16 0x860dd0
    virtual void FinishMove();                                                // 17 0x858610
    virtual float CalcRoll(const QAngle& angles, const Vector& velocity, float rollangle, float rollspeed); // 18 0x7b4cf0
    virtual void DecayPunchAngle();                                           // 19 0x858620
    virtual void CheckWaterJump();                                            // 20 0x858af0
    virtual void WaterMove();                                                 // 21 0x859000
    virtual bool Unk_22();                                                    // 22 0x074430: returns true
    virtual void WaterJump();                                                 // 23 0x858f50: clamps m_flWaterJumpTime to 10000
    virtual void Friction();                                                  // 24 0x8599c0
    virtual void AirAccelerate(Vector& wishdir, float wishspeed, float accel); // 25 0x859bf0
    virtual void AirMove();                                                   // 26 0x859d00
    virtual bool CanAccelerate();                                             // 27 0x859ea0
    virtual void Accelerate(Vector& wishdir, float wishspeed, float accel, bool bIgnoreTimescale = false); // 28 0x859ec0: the 4th argument ([rsp+0x28] at entry) skips the host_timescale scaling; guess: parameter name
    virtual void WalkMove();                                                  // 29 0x85a220
    virtual bool Unk_30();                                                    // 30 0x074430: returns true
    virtual void StayOnGround();                                              // 31 0x85a060
    virtual float Unk_32();                                                   // 32 0x761ee0: returns 140.0f
    virtual void FullWalkMove();                                              // 33 0x85a6e0: SDK FullWalkMove head (CheckWater/StartGravity/WaterJump)
    virtual void OnJump(float fImpulse) {}                                    // 34 0x074100
    virtual int GetCheckInterval(IntervalType_t type);                        // 35 0x8577a0
    virtual void StartGravity();                                              // 36 0x858a10: str "StartGravity"
    virtual void FinishGravity();                                             // 37 0x859b80
    virtual void AddGravity();                                                // 38 0x85d180: str "AddGravity"
    virtual bool CheckJumpButton();                                           // 39 0x85b290
    virtual void Unk_40() {}                                                  // 40 0x074100 (empty in this game; FullLadderMove calls it before the move)
    virtual void FullTossMove();                                              // 41 0x8614c0: passes "FullTossMovePreGravity" / "FullTossMoveBaseVelocity" / "FullTossMovePush" to CheckVelocity
    virtual void FullLadderMove();                                            // 42 0x85b5e0: SDK FullLadderMove body (CheckWater, jump button, TryPlayerMove with the base velocity added) plus the slot 40 call
    virtual void FullCustomMove() {}                                          // 43 0x074100 (PlayerMove case MOVETYPE_CUSTOM; empty in CGameMovement)
    virtual int TryPlayerMove();                                              // 45 0x761ef0: TryPlayerMove(NULL, NULL); StepMove 0x859610 calls slot 44 with (NULL, NULL) directly
    virtual int TryPlayerMove(Vector* pFirstDest, trace_t* pFirstTrace);      // 44 0x85b6b0 (MSVC lists overloads in reverse)
    virtual void OnTryPlayerMoveCollision(const Vector& start, const Vector& end, trace_t& tr) {} // 46 0x074100 (TryPlayerMove client.dll:0x85b9b0 passes start, end, trace)
    virtual bool LadderMove();                                                // 47 0x85c120: LadderDistance/LadderMask/OnLadder calls
    virtual bool OnLadder(trace_t& trace);                                    // 48 0x85c0e0
    virtual float LadderDistance() const { return 2.0f; }                     // 49 0x761f00
    virtual uint64_t LadderMask() const;                                      // 50 0x761f10: returns 0x83011 (same body as PlayerSolidMask; LadderMove passes 64-bit mask to TracePlayerBBox)
    virtual float ClimbSpeed() const { return 200.0f; }                       // 51 0x761f20 (MAX_CLIMB_SPEED)
    virtual float LadderLateralMultiplier() const { return 1.0f; }            // 52 0x6673d0
    virtual int ClipVelocity(Vector& in, Vector& normal, Vector& out, float overbounce); // 53 0x85d270
    virtual int CheckStuck();                                                 // 54 0x85d690
    virtual bool Unk_55();                                                    // 55 0x074440: returns false
    virtual bool CheckWater();                                                // 56 0x85dd20: calls GetWaterCheckPosition x3
    virtual void GetWaterCheckPosition(int waterLevel, Vector* pos);          // 57 0x85dc00
    virtual void CategorizePosition(bool bArg = false);                       // 58 0x85ea60: takes one argument, every caller passes 0 (StepMove, FinishUnDuckJump); guess: bool, purpose unknown
    virtual void CheckParameters();                                           // 59 0x858030
    virtual void ReduceTimers();                                              // 60 0x858320
    virtual void CheckFalling();                                              // 61 0x85f0b0
    virtual void PlayerRoughLandingEffects(float fvol);                       // 62 0x85f3c0
    virtual void Unk_63(const Vector& vecOrigin) {}                            // 63 0x074100: FullWalkMove passes the player origin after a hard landing (0x85aae7)
    virtual void ResetGetWaterContentsForPointCache();                        // 64 0x85da80
    virtual void Duck();                                                      // 65 0x860760: SDK Duck body (buttonsChanged, HandleDuckingSpeedCrop, StartUnDuckJump)
    virtual void HandleDuckingSpeedCrop();                                    // 66 0x860520: m_iSpeedCropped, FL_DUCKING, ground entity
    virtual void FinishUnDuck();                                              // 67 0x85f940: SDK FinishUnDuck body
    virtual void FinishDuck();                                                // 68 0x85ffa0: SDK FinishDuck body (w229 near miss 741/743)
    virtual bool CanUnduck();                                                 // 69 0x85f630: ground-entity test, hull deltas, m_bDucked save
    virtual void UpdateDuckJumpEyeOffset();                                   // 70 0x85fca0: m_Local.m_nDuckJumpTimeMsecs
    virtual bool CanUnDuckJump(trace_t& trace);                               // 71 0x860600: 36-unit down trace, !traceUp.startsolid
    virtual void StartUnDuckJump();                                           // 72 0x860290: sets FL_DUCKING, m_bDucked, duck view offset, hull delta, FixPlayerCrouchStuck (SDK StartUnDuckJump; SDK order CanUnDuckJump / StartUnDuckJump / FinishUnDuckJump)
    virtual void FinishUnDuckJump(trace_t& trace);                            // 73 0x85fd30: SDK FinishUnDuckJump (reads trace.fraction, ends with CategorizePosition)
    virtual void SetDuckedEyeOffset(float duckFraction);                      // 74 0x860440
    virtual void FixPlayerCrouchStuck(bool moveup);                           // 75 0x85f4a0: TestPlayerPosition loop
    virtual void CategorizeGroundSurface(trace_t& pm);                        // 76 0x857cd0
    virtual bool InWater();                                                   // 77 0x85da70: m_nWaterLevel > WL_Feet
    virtual CBaseHandle TestPlayerPosition(const Vector& pos, int collisionGroup, trace_t& pm); // 78 0x857af0
    virtual void PlaySwimSound();                                             // 79 0x85b270: str "Player.Swim"
    virtual void SetGroundEntity(trace_t* pm);                                // 80 0x85e0a0
    virtual void StepMove(Vector& vecDestination, trace_t& trace);            // 81 0x859610
    virtual ITraceFilter* LockTraceFilter(int collisionGroup);                // 82 0x8576d0: SDK body (s_TraceFilter[s_nTraceFilterCount++], MAX_NESTING 8)
    virtual void UnlockTraceFilter(ITraceFilter*& pFilter);                   // 83 0x857780: --s_nTraceFilterCount; pFilter = NULL
    virtual bool GameHasLadders() const;                                      // 84 0x074430: returns true // guess: SDK order

    // Non-virtual members (SDK order). Only those a recorded function calls are declared.
    void FullNoClipMove(float factor, float maxacceleration);        // client.dll:0x85ae60, server.dll:0x855170 (PlayerMove case MOVETYPE_NOCLIP)
    void FullObserverMove();                                       // client.dll:0x85ab30, server.dll:0x854e40 (PlayerMove case MOVETYPE_OBSERVER)
    void PushEntity(Vector& push, trace_t* pTrace);                // expanded in FullTossMove client.dll:0x8617ce and PerformFlyCollisionResolution 0x8613d4
    void PerformFlyCollisionResolution(trace_t& pm, Vector& move); // client.dll:0x861280 (follows FullTossMove's PushEntity)
    float ComputeConstraintSpeedFactor();      // client.dll:0x857d90, server.dll:0x851e80 (SDK name; CheckParameters multiplies m_flMaxSpeed by it)
    void CheckVelocity(const char* pszCaller); // client.dll:0x85cb40; callers pass their own name ("FinishGravity", "StartGravity", "AddGravity") // guess: parameter name

    enum {
        MAX_PC_CACHE_SLOTS = 3,
    };

    // Data members: public SDK gamemovement.h order; offsets from this build. The one object of the class is the
    // statically initialised global (client.dll:0x10b38d0 / server.dll:0x11f10b0, 0x950 bytes, scalar deleting
    // destructor size 0x950 at client.dll:0x76215a): its image holds the vtable, the map's less function and
    // sentinels, and 1.0f at +0x94c; everything else is zero.
    CBasePlayer* player;      // +0x08
    CMoveData* mv;            // +0x10
    int m_nOldWaterLevel;     // +0x18 (SDK position; no reader identified yet)
    float m_flWaterEntryTime; // +0x1c (CheckWater client.dll:0x85dd20 stores a float at 0x85e074)
    int m_nOnLadder;          // +0x20 (SDK position; no reader identified yet)
    Vector m_vecForward;      // +0x24 (CheckWaterJump client.dll:0x858af0 copies it first: SDK `Vector forward = m_vecForward`)
    Vector m_vecRight;        // +0x30
    Vector m_vecUp;           // +0x3c

    // Cached point contents: 64-bit contents in this build; ResetGetWaterContentsForPointCache (client.dll:0x85da80)
    // stores -1 into [player][slot] for 32 players x 3 slots starting at +0x48 (stride 0x18 per player).
    // guess: the first dimension is MAX_PLAYERS + 1 (33) for both arrays, as for m_flStuckCheckTime: it is the size
    // that puts m_bSpeedCropped exactly at +0x804; with 32 there would be 60 bytes nothing reads.
    uint64_t m_CachedGetPointContents[MAX_PLAYERS + 1][MAX_PC_CACHE_SLOTS];    // +0x48
    Vector m_CachedGetPointContentsPoint[MAX_PLAYERS + 1][MAX_PC_CACHE_SLOTS]; // +0x360

    bool m_bSpeedCropped;       // +0x804 (ProcessMovement client.dll:0x858400 clears it; HandleDuckingSpeedCrop 0x860520)
    bool m_bProcessingMovement; // +0x805 (ProcessMovement sets and clears it)
    bool m_bInStuckTest;        // +0x806 (ProcessMovement clears it; CheckStuck 0x85d690)

    // Not in the public SDK: player index -> time, read and filled by CheckVelocity (client.dll:0x85cb40; int keys
    // compared by client.dll:0x0b8a40, float element, unsigned-short indices; destroyed by the destructor at
    // client.dll:0x762146). // guess: name (the last time CheckVelocity reported a bad velocity for that player)
    CUtlMap<int, float> m_mapLastVelocityWarningTime; // +0x808

    float m_flStuckCheckTime[MAX_PLAYERS + 1][2]; // +0x830 Last time we did a full test (CheckStuck client.dll:0x85d8f1 reads [i][1])
    ITraceListData* m_pTraceListData;             // +0x938 (SDK position; no reader identified yet)
    int m_nTraceCount;                            // +0x940 (ProcessMovement clears it; TracePlayerBBox / TestPlayerPosition increment it)
    // Not in the public SDK: the ground plane normal. CategorizeGroundSurface (client.dll:0x857cd0) copies
    // trace.m_vHitNormal here; ProcessMovement and SetGroundEntity (0x85e305) reset it to (0, 0, 1). // guess: name
    Vector m_vecGroundNormal;                     // +0x944
};
static_assert(offsetof(CGameMovement, player) == 0x08, "CGameMovement::player");
static_assert(offsetof(CGameMovement, mv) == 0x10, "CGameMovement::mv");
static_assert(offsetof(CGameMovement, m_vecForward) == 0x24, "CGameMovement::m_vecForward");
static_assert(offsetof(CGameMovement, m_CachedGetPointContents) == 0x48, "CGameMovement::m_CachedGetPointContents");
static_assert(offsetof(CGameMovement, m_bSpeedCropped) == 0x804, "CGameMovement::m_bSpeedCropped");
static_assert(offsetof(CGameMovement, m_mapLastVelocityWarningTime) == 0x808, "CGameMovement::m_mapLastVelocityWarningTime");
static_assert(offsetof(CGameMovement, m_flStuckCheckTime) == 0x830, "CGameMovement::m_flStuckCheckTime");
static_assert(offsetof(CGameMovement, m_nTraceCount) == 0x940, "CGameMovement::m_nTraceCount");
static_assert(offsetof(CGameMovement, m_vecGroundNormal) == 0x944, "CGameMovement::m_vecGroundNormal");
static_assert(sizeof(CGameMovement) == 0x950, "CGameMovement size");

// ---- CDCGGameMovement (the game's class; RTTI .?AVCDCGGameMovement@@) ----
// It adds no data (same 0x950 bytes) and, by the macOS vtables, overrides only the destructor.
class CDCGGameMovement : public CGameMovement {
public:
    virtual ~CDCGGameMovement() {} // client.dll:0x762130 / server.dll:0x39f6a0 (scalar deleting destructor)
};
static_assert(sizeof(CDCGGameMovement) == 0x950, "CDCGGameMovement size");
