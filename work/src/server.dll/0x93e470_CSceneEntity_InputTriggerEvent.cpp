// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::InputTriggerEvent.
#define GAME_DLL
#include "../../include/source2/server_entities.h"
#include "../../include/source2/entity_io.h"

// Input values arrive converted to a number type (as in server.dll:0x704de0)
inline int InputValueInt(const CVariantBase<>& value) {
    int nValue;
    if (value.m_type == FIELD_FLOAT32)
        nValue = static_cast<int>(value.m_flValue);
    else if (value.m_type == FIELD_FLOAT64)
        nValue = static_cast<int>(value.m_dValue);
    else
        nValue = value.m_nValue;
    return nValue;
}

// server.dll:0x93e470 (356 B)
void CSceneEntity::InputTriggerEvent(inputdata_t& inputdata) {
    CBaseEntity* pActivator = this; // at some point, find this from the inputdata

    switch (InputValueInt(inputdata.value)) {
    case 1:
        m_OnTrigger1.FireOutput(pActivator, this);
        break;
    case 2:
        m_OnTrigger2.FireOutput(pActivator, this);
        break;
    case 3:
        m_OnTrigger3.FireOutput(pActivator, this);
        break;
    case 4:
        m_OnTrigger4.FireOutput(pActivator, this);
        break;
    case 5:
        m_OnTrigger5.FireOutput(pActivator, this);
        break;
    case 6:
        m_OnTrigger6.FireOutput(pActivator, this);
        break;
    case 7:
        m_OnTrigger7.FireOutput(pActivator, this);
        break;
    case 8:
        m_OnTrigger8.FireOutput(pActivator, this);
        break;
    case 9:
        m_OnTrigger9.FireOutput(pActivator, this);
        break;
    case 10:
        m_OnTrigger10.FireOutput(pActivator, this);
        break;
    case 11:
        m_OnTrigger11.FireOutput(pActivator, this);
        break;
    case 12:
        m_OnTrigger12.FireOutput(pActivator, this);
        break;
    case 13:
        m_OnTrigger13.FireOutput(pActivator, this);
        break;
    case 14:
        m_OnTrigger14.FireOutput(pActivator, this);
        break;
    case 15:
        m_OnTrigger15.FireOutput(pActivator, this);
        break;
    case 16:
        m_OnTrigger16.FireOutput(pActivator, this);
        break;
    }
}
