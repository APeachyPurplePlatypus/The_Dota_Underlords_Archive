// src: RTTI .?AVCDACInputMode_Default@@ (vtable client.dll:0xe2e610 slot 1 -> 0x657c60)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_input.h"
#include "source2/client_dac_input_mode.h"
#include "source2/interfaces/iinputservice.h"

static inline float ClampFloat(float flVal, float flMin, float flMax) {
    if (flVal < flMin)
        return flMin;
    if (flVal > flMax)
        return flMax;
    return flVal;
}

static inline int ClampInt(int nVal, int nMin, int nMax) {
    if (nVal < nMin)
        return nMin;
    if (nVal > nMax)
        return nMax;
    return nVal;
}

// client.dll:0x657c60 (455 B, 3-chunk chain)
void CDACInputMode_Default::StartUnitDrag(C_DAC_NPC* pUnit) {
    if (!pUnit)
        return;

    g_DACInput.SetHoveredUnit(-1, false);

    if (const CEntityIdentity* pId = pUnit->m_pEntity) {
        uint32_t nHandle = pId->m_EHandle;
        int nSerial = (int)(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) - (int)(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        m_hDraggedUnit.m_Index = ((uint32_t)nSerial << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
    } else {
        m_hDraggedUnit.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }

    IInputService* pInput = g_pInputService;
    m_bDraggingUnit = true;
    m_bActive = true;
    m_bDragMoved = false;
    m_nDraggedUnitServerEntIndex = pUnit->m_nServerEntIndex;
    m_bDragFromShop = false;
    Vector2D* __restrict pDragOffset = &m_vecDragOffset;
    pDragOffset->x = 0.0f;
    pDragOffset->y = 0.0f;
    pInput->GetCursorPos(&m_nDragStartMouseX, &m_nDragStartMouseY);

    Vector vecPos = pUnit->m_pGameSceneNode->GetAbsOrigin();

    float flBenchMinX = GetBenchScale() * -512.0f;
    float flBenchMaxX = GetBenchScale() * 512.0f;

    float flX = ClampFloat(vecPos.x, -512.0f, 511.0f);
    float flY = vecPos.y;
    if (flY > 511.0f)
        flY = 511.0f;

    if (flY < -512.0f) {
        float flClampedX = ClampFloat(flX, flBenchMinX, flBenchMaxX);
        int nCellX = (int)((flClampedX - flBenchMinX) / (GetBenchScale() * 128.0f));
        m_nDragStartCellX = ClampInt(nCellX, 0, 7);
        m_nDragStartCellY = -1;
    } else {
        float flDx = flX - (-512.0f);
        float flDy = flY - (-512.0f);
        m_nDragStartCellX = ClampInt((int)(flDx / 128.0f), 0, 7);
        m_nDragStartCellY = ClampInt((int)(flDy / 128.0f), 0, 7);
    }
}
