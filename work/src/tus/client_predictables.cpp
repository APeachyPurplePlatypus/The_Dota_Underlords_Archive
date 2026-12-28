// The predicted entities leave and enter the lists of the prediction object.
// src: public Source SDK 2013 game/client/prediction.cpp (CheckPredictConvar, ShutdownPredictables); assert records of
//      CUtlSortVector<C_BaseEntity*, CEntIndexLessFunc> (client.dll:0xe604f8, 0xe60568). One /GL group: the link drops the object of
//      RemovePredictable, which does not read it.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_prediction.h"
#include "source2/prediction_entity_data.h"
#include "source2/tier1/convar.h"

extern int LOG_PREDICTION_CHANNEL; // src: client.dll:0x115d60c; guess: name

// public Source SDK ConVar_ServerBounded: the value goes through a virtual function
class CBoundedCvar_Predict : public ConVar {
public:
    virtual float GetFloat() const; // slot 13, client.dll:0x87e7e0
    virtual int GetInt() const;     // slot 14, client.dll:0x8182f0
};
extern CBoundedCvar_Predict cl_predict; // src: client.dll:0x1175a70

// client.dll:0x883270 (344 B)
void CPrediction::RemovePredictable(C_BaseEntity* pEntity) {
    if (pEntity)
        GetPredictables(pEntity->m_nSplitUserPlayerPredictionSlot).FindAndRemove(pEntity);
}

// public Source SDK C_BaseEntity::ShutdownPredictable
inline void ShutdownPredictable(C_BaseEntity* pEntity) {
    g_Prediction.RemovePredictable(pEntity);
    delete pEntity->m_pIntermediateData;
    pEntity->m_pIntermediateData = nullptr;
    pEntity->SetPredictable(false);
}

inline void CPrediction::ShutdownPredictables() {
    for (int nSlot = 0; nSlot < static_cast<unsigned int>(1); ++nSlot) {
        m_bInShutdown = true;
        PredictableList_t& predictables = m_Split[nSlot].m_Predictables;
        int nShutdownCount = 0;
        int nReleaseCount = 0;
        for (int i = predictables.Count() - 1; i >= 0; --i) {
            C_BaseEntity* pEntity = predictables[i];
            if (!pEntity)
                continue;
            if (pEntity->m_bPredictable) {
                ShutdownPredictable(pEntity);
                ++nShutdownCount;
            } else {
                UTIL_Remove(pEntity);
                ++nReleaseCount;
            }
        }
        if (nReleaseCount > 0 || nShutdownCount > 0) {
            if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
                LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "CL:  shutdown %i predictable entities and %i client-created entities\n",
                                  nShutdownCount, nReleaseCount);
        }
        m_bInShutdown = false;
    }
}

// client.dll:0x87fac0 (540 B). Does not match and has no row: 835 B in this link, because RemovePredictable is expanded here; the shipped
// link has a second caller (0x7c5500) and keeps the call. Open besides that: the bound of the loops over the slots and the virtual call of
// cl_predict (PARKED.md).
void CPrediction::CheckPredictConvar() {
    m_bCLPredictValue = cl_predict.GetInt() != 0;
    if (m_bCLPredictValue != m_bOldCLPredictValue) {
        if (m_bCLPredictValue) {
            if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
                LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "ReinitPredictables due to convar change\n");
            ReinitPredictables();
        }
        for (int nSlot = 0; nSlot < static_cast<unsigned int>(1); ++nSlot)
            m_Split[nSlot].m_nServerCommandsAcknowledged = 0;
        m_nPreviousStartFrame = -1;
        if (!m_bCLPredictValue) {
            if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
                LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "ShutdownPredictables due to convar change\n");
            ShutdownPredictables();
        }
    }
    m_bOldCLPredictValue = m_bCLPredictValue;
}

