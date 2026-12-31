#pragma once
// src: RTTI (.?AVC_HLTVCamera@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@, .?AVCUserCmd@@ in client.dll)
//      str "game_newmap" @ 0xd64378, "hltv_cameraman" @ 0xe8a358, "hltv_fixed" @ 0xe8a368,
//          "hltv_chase" @ 0xe8a580, "hltv_message" @ 0xe8a590, "hltv_title" @ 0xe8a558,
//          "hltv_versioninfo" @ 0xe8a568, "tv_transmitall" @ 0xe8a530
// Canonical Source 2 C_HLTVCamera header (reads gameeventlistener.h, client_entities.h, client_input_commands.h).

#include <stddef.h>
#include <stdint.h>

#include "gameeventlistener.h"
#include "client_entities.h"
#include "client_input_commands.h"

struct CHLTVCameraDelegate {
    void* m_pObject;
    void (*m_pFunction)();
};
static_assert(sizeof(CHLTVCameraDelegate) == 0x10, "CHLTVCameraDelegate size");

class IHLTVNetworkMessageDispatcher {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void RegisterMessageHandler(void* pSink, CHLTVCameraDelegate* pDelegate, void* pMsgDesc, int32_t nPriority); // slot 12 (+0x60)
    virtual void UnregisterMessageHandler(void* pSink, CHLTVCameraDelegate* pDelegate, void* pMsgDesc);                  // slot 13 (+0x68)
};

class IHLTVConVarSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void* FindVar(const char* pszName); // slot 19 (+0x98)
};

struct CHLTVCameraClientMsgSink {
    uint8_t m_Opaque00[0x38]; // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque network message listener sub-object (destroyed via client.dll:0x2598d0)
    ~CHLTVCameraClientMsgSink(); // src: client.dll:0x2598d0
};
static_assert(sizeof(CHLTVCameraClientMsgSink) == 0x38, "CHLTVCameraClientMsgSink size");

struct CHLTVViewSetup {
    uint8_t m_Opaque00[0x3e8]; // +0x000..+0x3e8 // RULE-EXCEPTION: filler-member, opaque CViewSetup prefix before fov (+0x3e8)
    float m_flFov;             // +0x3e8
    float m_flFovViewmodel;    // +0x3ec
    Vector m_vecOrigin;        // +0x3f0
    uint8_t m_Opaque3FC[0x18]; // +0x3fc..+0x414 // RULE-EXCEPTION: filler-member, opaque CViewSetup fields between origin and angles
    QAngle m_angAngles;        // +0x414
    uint8_t m_Opaque420[0x50]; // +0x420..+0x470 // RULE-EXCEPTION: filler-member, opaque CViewSetup fields after angles
    int32_t m_nField470;       // +0x470 1 in the game's camera view (client.dll:0x65f439)
    uint8_t m_Opaque474[0x9c]; // +0x474..+0x510 // RULE-EXCEPTION: filler-member, opaque CViewSetup fields before m_flDofParams
    float m_flDofParams[8];    // +0x510 filled by the camera manager (client.dll:0x65f62d); guess: name
};
static_assert(offsetof(CHLTVViewSetup, m_nField470) == 0x470, "CHLTVViewSetup::m_nField470");
static_assert(offsetof(CHLTVViewSetup, m_flDofParams) == 0x510, "CHLTVViewSetup::m_flDofParams");
static_assert(offsetof(CHLTVViewSetup, m_flFov) == 0x3e8, "CHLTVViewSetup::m_flFov");
static_assert(offsetof(CHLTVViewSetup, m_vecOrigin) == 0x3f0, "CHLTVViewSetup::m_vecOrigin");
static_assert(offsetof(CHLTVViewSetup, m_angAngles) == 0x414, "CHLTVViewSetup::m_angAngles");

class CHLTVPlayerEntity : public C_BaseCombatCharacter {
public:
    virtual void v302();
    virtual void CalcView(Vector& eyeOrigin, QAngle& eyeAngles, float& zNear, float& zFar, float& fov); // slot 303 (+0x978)
    virtual void CalcViewModelView(const Vector& eyeOrigin, const QAngle& eyeAngles);                    // slot 304 (+0x980)
};

struct CHLTVEntityList {
    uint8_t m_Opaque00[0x18];       // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque CGameEntitySystem header before entity list chunks (+0x18)
    CEntityIdentity* m_pChunks[64]; // +0x18

    C_BaseEntity* GetBaseEntity(int32_t nIndex) const {
        if (static_cast<uint32_t>(nIndex) > 0x7FFEu) {
            return nullptr;
        }
        int32_t nChunk = nIndex >> 9;
        if (static_cast<uint32_t>(nChunk) > 0x3Fu) {
            return nullptr;
        }
        CEntityIdentity* pChunk = m_pChunks[nChunk];
        if (!pChunk) {
            return nullptr;
        }
        CEntityIdentity* pIdent = &pChunk[nIndex & 0x1FF];
        if (!pIdent) {
            return nullptr;
        }
        if ((pIdent->m_EHandle & 0x7FFFu) != static_cast<uint32_t>(nIndex)) {
            return nullptr;
        }
        return static_cast<C_BaseEntity*>(static_cast<void*>(pIdent->m_pInstance));
    }
};

extern IHLTVNetworkMessageDispatcher* g_pHLTVNetMsgDispatcher; // src: client.dll:0x118f6e0
extern void* g_pHLTVNetMsgDesc;                                // src: client.dll:0x118ea88
extern IHLTVConVarSystem* g_pHLTVConVarSystem;                 // src: client.dll:0x111bb48
extern void* g_pTVTransmitAllConVar;                           // src: client.dll:0x118eaa8
extern CHLTVEntityList* g_pHLTVEntityList;                     // src: client.dll:0x118d6b0

extern void HLTV_OnServerTickMsg(); // src: client.dll:0x863cb0

class C_HLTVCamera : public CGameEventListener {
public:
    C_HLTVCamera();
    virtual void FireGameEvent(IGameEvent* event) override; // slot 1 (+0x08), src: client.dll:0x865390
    virtual void Init();              // slot 2 (+0x10), src: client.dll:0x8639e0
    virtual void Shutdown();          // slot 3 (+0x18), src: client.dll:0x863b50
    virtual void Reset();             // slot 4 (+0x20), src: client.dll:0x863bb0
    virtual void CalcView(CHLTVViewSetup* pSetup); // slot 5 (+0x28), src: client.dll:0x865120
    virtual void SetMode(int iMode);  // slot 6 (+0x30), src: client.dll:0x865280
    virtual int GetMode();            // slot 7 (+0x38), src: client.dll:0x864790

    void SetPrimaryTarget(int nEntity);                                        // src: client.dll:0x865290
    void CalcChaseCamView(Vector& eyeOrigin, QAngle& eyeAngles);               // src: client.dll:0x863cc0
    void CalcInEyeCamView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov);   // src: client.dll:0x8647a0
    void CalcRoamingView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov);    // src: client.dll:0x864a80
    void CalcFixedView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov);      // src: client.dll:0x864ec0

    CHLTVCameraClientMsgSink m_ClientMsgSink; // +0x010..+0x048
    int32_t m_nCameraMode;                    // +0x048
    int32_t m_iCameraMan;                     // +0x04c
    Vector m_vCamOrigin;                      // +0x050
    QAngle m_aCamAngle;                       // +0x05c
    int32_t m_iTraget1;                       // +0x068
    int32_t m_iTraget2;                       // +0x06c
    float m_flFOV;                            // +0x070
    float m_flOffset;                         // +0x074
    float m_flDistance;                       // +0x078
    float m_flLastDistance;                   // +0x07c
    float m_flTheta;                          // +0x080
    float m_flPhi;                            // +0x084
    float m_flInertia;                        // +0x088
    float m_flLastAngleUpdateTime;            // +0x08c
    int32_t m_nLastTick;                      // +0x090
    union {
        char m_szTitleText[64];               // +0x094..+0x0d4 (V_strncpy 0x40 from "hltv_title"/"text")
        bool m_bEntityPacketReceived;         // legacy alias at +0x094 (Init clears first byte)
    };
    CVerifiedUserCmd m_LastCmd;               // +0x0d8..+0x428
    int32_t m_nCmdSeq;                        // +0x428
    int32_t m_nVersion;                       // +0x42c (set from "hltv_versioninfo"/"version")
    bool m_bInitialized;                      // +0x430
    uint8_t m_nAlign431[7];                   // +0x431..+0x438
};
static_assert(offsetof(C_HLTVCamera, m_ClientMsgSink) == 0x010, "C_HLTVCamera::m_ClientMsgSink");
static_assert(offsetof(C_HLTVCamera, m_nCameraMode) == 0x048, "C_HLTVCamera::m_nCameraMode");
static_assert(offsetof(C_HLTVCamera, m_iCameraMan) == 0x04c, "C_HLTVCamera::m_iCameraMan");
static_assert(offsetof(C_HLTVCamera, m_nLastTick) == 0x090, "C_HLTVCamera::m_nLastTick");
static_assert(offsetof(C_HLTVCamera, m_LastCmd) == 0x0d8, "C_HLTVCamera::m_LastCmd");
static_assert(offsetof(C_HLTVCamera, m_bInitialized) == 0x430, "C_HLTVCamera::m_bInitialized");
static_assert(sizeof(C_HLTVCamera) == 0x438, "C_HLTVCamera size");
