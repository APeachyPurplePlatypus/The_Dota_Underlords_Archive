// src: RTTI (.?AVCDACPrediction@@, .?AVCPrediction@@, .?AV?$CTier4AppSystem@VIPrediction@@$0A@@@, .?AVIVConCommDataReceived@@)
//      str "-curtimeasserts" @ 0xd6de38; disasm client.dll:0x034d70 (187 B), ~CPrediction client.dll:0x64e2c0

#include <stddef.h>
#include <stdint.h>

#include "source2/appframework/tier_app_systems.h"
#include "source2/mathlib/vector.h"
#include "source2/tier0_commandline.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class IPrediction : public IAppSystem {
public:
    virtual ~IPrediction() {}
};

template <class IInterface, int ConVarFlag = 0>
class CTier4AppSystem : public CTier3AppSystem<IInterface, ConVarFlag> {};

class IVConCommDataReceived {
public:
    virtual void OnVConCommDataReceived(const void* pData) = 0;
};

// src: guess - per-split prediction subobject initialized in CPrediction::CPrediction (client.dll:0x034d70)
struct PredictionSplit_t {
    PredictionSplit_t()
        : m_bOldCLPredictValue(false)
        , m_bEnginePaused(false)
        , m_bInPrediction(false)
        , m_bFirstTimePredicted(false)
        , m_bPreviousAckHadErrors(false)
        , m_bUseServerSimulation(false)
        , m_bPerformEquations(false)
        , m_vecLastOrigin{}
        , m_angLastAngles{}
        , m_nPreviousStartFrame(-1)
        , m_nCommandsPredicted(0)
        , m_bFirstPredictionFrame(true) {}

    bool m_bOldCLPredictValue;        // +0x00
    bool m_bEnginePaused;             // +0x01
    bool m_bInPrediction;             // +0x02
    bool m_bFirstTimePredicted;       // +0x03
    bool m_bPreviousAckHadErrors;     // +0x04
    bool m_bUseServerSimulation;      // +0x05
    bool m_bPerformEquations;         // +0x06
    Vector m_vecLastOrigin;           // +0x08
    uint32_t m_nOriginFlags;          // +0x14
    QAngle m_angLastAngles;           // +0x18
    int32_t m_nPreviousStartFrame;    // +0x24
    int32_t m_nCommandsPredicted;     // +0x28
    bool m_bFirstPredictionFrame;     // +0x2c
    uint32_t m_nIncomingPacketNumber; // +0x30
    float m_flLastServerWorldTime;    // +0x34
    int32_t m_nServerCommandsAcked;   // +0x38
    int32_t m_nIdealPitch;            // +0x3c
    void* m_pMoveHelper;              // +0x40
};
static_assert(offsetof(PredictionSplit_t, m_vecLastOrigin) == 0x08, "m_vecLastOrigin");
static_assert(offsetof(PredictionSplit_t, m_angLastAngles) == 0x18, "m_angLastAngles");
static_assert(offsetof(PredictionSplit_t, m_nPreviousStartFrame) == 0x24, "m_nPreviousStartFrame");
static_assert(offsetof(PredictionSplit_t, m_nCommandsPredicted) == 0x28, "m_nCommandsPredicted");
static_assert(offsetof(PredictionSplit_t, m_bFirstPredictionFrame) == 0x2c, "m_bFirstPredictionFrame");
static_assert(sizeof(PredictionSplit_t) == 0x48, "PredictionSplit_t size");

class CPrediction : public CTier4AppSystem<IPrediction>, public IVConCommDataReceived {
public:
    CPrediction()
        : m_bCurTimeAsserts(CommandLine()->FindParm("-curtimeasserts", nullptr) != 0)
        , m_Split()
        , m_strLogName()
        , m_vecTrackedEntities() {}

    ~CPrediction() override; // src: client.dll:0x64e2c0
    void OnVConCommDataReceived(const void* pData) override;

    void* m_pLocalPlayer;                     // +0x30
    void* m_pGameMovement;                    // +0x38
    void* m_pMoveData;                        // +0x40
    void* m_pClientEntityList;                // +0x48
    void* m_pWorldSession;                    // +0x50
    void* m_pPhysicsScene;                    // +0x58
    void* m_pPredictionSystem;                // +0x60
    CUtlVector<void*> m_vecPredictedEntities; // +0x68
    void* m_pCommandContext;                  // +0x80
    void* m_pLastCommand;                     // +0x88
    void* m_pCurrentCommand;                  // +0x90
    void* m_pSimulationTime;                  // +0x98
    void* m_pTickBase;                        // +0xa0
    void* m_pErrorHistory;                    // +0xa8
    void* m_pPredictionCopy;                  // +0xb0
    void* m_pFieldTable;                      // +0xb8
    bool m_bInitialized;                      // +0xc0
    bool m_bCurTimeAsserts;                   // +0xc1
    PredictionSplit_t m_Split;                // +0xc8..+0x110
    CUtlString m_strLogName;                  // +0x110
    void* m_pReserved118;                     // +0x118
    CUtlVector<void*> m_vecTrackedEntities;   // +0x120
};
static_assert(offsetof(CPrediction, m_vecPredictedEntities) == 0x68, "m_vecPredictedEntities");
static_assert(offsetof(CPrediction, m_bCurTimeAsserts) == 0xc1, "m_bCurTimeAsserts");
static_assert(offsetof(CPrediction, m_Split) == 0xc8, "m_Split");
static_assert(offsetof(CPrediction, m_strLogName) == 0x110, "m_strLogName");
static_assert(offsetof(CPrediction, m_vecTrackedEntities) == 0x120, "m_vecTrackedEntities");

class CDACPrediction : public CPrediction {
public:
    CDACPrediction() {}
    ~CDACPrediction() override;
};

static CDACPrediction g_DACPrediction;
