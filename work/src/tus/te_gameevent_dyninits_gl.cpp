// src: RTTI (.?AVTE*_GameEvent_t@@, .?AVCTE*@@, .?AVCBaseTempEntity@@, .?AVCMsgTE*@@ in server.dll);
//      25 dynamic initializers at server.dll:0x08fee0..0x091a00 (4,680 B total).
//      Includes generated work/protos/gen/te.pb.cc directly so MSVC 14.29 /GL LTCG inlines the
//      real protoc 3.5.1 constructors and SharedCtor() bodies without pasting them.
// Canonical recipe: area=game (14.29.30148, --profile valve,
//      /GL /Ob3 /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).

#include <stddef.h>
#include <stdint.h>

#include "../../protos/gen/te.pb.cc"

// src: RTTI (.?AVCBaseTempEntity@@, .?AVCUtlSlot@@ in server.dll);
//      layout matches work/include/source2/loopmodegame.h CBaseTempEntityListNode (m_pNext at +0x40).
class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}

    static CBaseTempEntity* s_pTempEntities;

    CBaseTempEntity() {
        m_pNext = s_pTempEntities;
        s_pTempEntities = this;
    }

    const char* m_pszName;
    void* m_pClassInfo;
    void* m_pSerializer;
    uint64_t m_nFlags;
    uint64_t m_nPriority;
    uint64_t m_nNetworkID;
    void* m_pOwner;
    CBaseTempEntity* m_pNext; // +0x40
};
static_assert(offsetof(CBaseTempEntity, m_pNext) == 0x40, "CBaseTempEntity::m_pNext offset");
static_assert(sizeof(CBaseTempEntity) == 0x48, "CBaseTempEntity size");

CBaseTempEntity* CBaseTempEntity::s_pTempEntities = nullptr;

// src: RTTI (.?AV?$CNetMessagePB@$0...@@ in server.dll)
template <int MSG_ID, typename TMsg, int GROUP, int FLAGS, int REGISTERED>
class CNetMessagePB : public TMsg {
public:
    virtual ~CNetMessagePB() {}
};

// src: RTTI (.?AVCTE*@@ and .?AVTE*_GameEvent_t@@ in server.dll:0x08fee0..0x091a00)
#define DEFINE_TE_GAMEEVENT_DYNINIT(BaseName, MsgType, MsgId, GroupId) \
    class BaseName##_GameEvent_t : public CNetMessagePB<MsgId, MsgType, GroupId, 0, 1> { \
    public: \
        virtual ~BaseName##_GameEvent_t() {} \
    }; \
    class C##BaseName : public CBaseTempEntity { \
    public: \
        BaseName##_GameEvent_t m_Msg; \
    }; \
    C##BaseName g_##BaseName;

DEFINE_TE_GAMEEVENT_DYNINIT(TEArmorRicochet,   CMsgTEArmorRicochet,   401, 5) // server.dll:0x08fee0
DEFINE_TE_GAMEEVENT_DYNINIT(TEBeamEnts,        CMsgTEBeamEnts,        403, 5) // server.dll:0x090000
DEFINE_TE_GAMEEVENT_DYNINIT(TEBeamPoints,      CMsgTEBeamPoints,      404, 5) // server.dll:0x0900e0
DEFINE_TE_GAMEEVENT_DYNINIT(TEBeamRing,        CMsgTEBeamRing,        405, 5) // server.dll:0x0901c0
DEFINE_TE_GAMEEVENT_DYNINIT(TEBloodStream,     CMsgTEBloodStream,     418, 5) // server.dll:0x0902a0
DEFINE_TE_GAMEEVENT_DYNINIT(TEBSPDecal,        CMsgTEBSPDecal,        407, 5) // server.dll:0x090380
DEFINE_TE_GAMEEVENT_DYNINIT(TEBubbles,         CMsgTEBubbles,         408, 5) // server.dll:0x090510
DEFINE_TE_GAMEEVENT_DYNINIT(TEBubbleTrail,     CMsgTEBubbleTrail,     409, 5) // server.dll:0x0906a0
DEFINE_TE_GAMEEVENT_DYNINIT(TEDecal,           CMsgTEDecal,           410, 5) // server.dll:0x090780
DEFINE_TE_GAMEEVENT_DYNINIT(TEEffectDispatch,  CMsgTEEffectDispatch,  400, 5) // server.dll:0x090860
DEFINE_TE_GAMEEVENT_DYNINIT(TEEnergySplash,    CMsgTEEnergySplash,    412, 5) // server.dll:0x0909f0

// src: RTTI (.?AVCTEExplosion@@, .?AVTEExplosion_GameEvent_t@@; server.dll:0x090ad0, 0x8373d0, 0xa5e6d0)
// sizeof(TEExplosion_GameEvent_t) == 0x50 (0x8373d0), sizeof(CTEExplosion) == 0xa0 (0xa5e6d0);
// trailing 8 bytes at +0x98 are zero-initialized in CTEExplosion's constructor (0x090b77).
class TEExplosion_GameEvent_t : public CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1> {
public:
    virtual ~TEExplosion_GameEvent_t() {}
};
static_assert(sizeof(TEExplosion_GameEvent_t) == 0x50, "TEExplosion_GameEvent_t size");

class CTEExplosion : public CBaseTempEntity {
public:
    CTEExplosion() : m_pExplosionData(nullptr) {}
    TEExplosion_GameEvent_t m_Msg; // +0x48
    void* m_pExplosionData;        // +0x98, src: guess - zeroed POD member in CTEExplosion (0x090b77)
};
static_assert(sizeof(CTEExplosion) == 0xa0, "CTEExplosion size");
CTEExplosion g_TEExplosion; // server.dll:0x090ad0

DEFINE_TE_GAMEEVENT_DYNINIT(TEFizz,            CMsgTEFizz,            413, 5) // server.dll:0x090c80
DEFINE_TE_GAMEEVENT_DYNINIT(TEDust,            CMsgTEDust,            420, 5) // server.dll:0x090d50
DEFINE_TE_GAMEEVENT_DYNINIT(TEShatterSurface,  CMsgTEShatterSurface,  414, 5) // server.dll:0x090e30
DEFINE_TE_GAMEEVENT_DYNINIT(TEGlowSprite,      CMsgTEGlowSprite,      415, 5) // server.dll:0x090fd0
DEFINE_TE_GAMEEVENT_DYNINIT(TEImpact,          CMsgTEImpact,          416, 5) // server.dll:0x0911b0
DEFINE_TE_GAMEEVENT_DYNINIT(TELargeFunnel,     CMsgTELargeFunnel,     421, 5) // server.dll:0x091340
DEFINE_TE_GAMEEVENT_DYNINIT(TEMuzzleFlash,     CMsgTEMuzzleFlash,     417, 5) // server.dll:0x091410
DEFINE_TE_GAMEEVENT_DYNINIT(TEPhysicsProp,     CMsgTEPhysicsProp,     423, 5) // server.dll:0x0914f0
DEFINE_TE_GAMEEVENT_DYNINIT(TEPlayerDecal,     CMsgTEPlayerDecal,     424, 5) // server.dll:0x0915e0
DEFINE_TE_GAMEEVENT_DYNINIT(TEProjectedDecal,  CMsgTEProjectedDecal,  425, 5) // server.dll:0x0916c0
DEFINE_TE_GAMEEVENT_DYNINIT(TESmoke,           CMsgTESmoke,           426, 5) // server.dll:0x091850
DEFINE_TE_GAMEEVENT_DYNINIT(TESparks,          CMsgTESparks,          422, 5) // server.dll:0x091920
DEFINE_TE_GAMEEVENT_DYNINIT(TEWorldDecal,      CMsgTEWorldDecal,      411, 5) // server.dll:0x091a00
