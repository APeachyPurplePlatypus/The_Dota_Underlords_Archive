// src: RTTI (.?AVCStylePropertyContextUIPosition@panorama@@, client.dll:0xb52510 neighbor),
//      guess - fills unset or duplicate entries of the 4-slot panorama tooltip/context-menu position order
//      (client.dll:0xb53050, 456 B, 3 chunks)

#include <stdint.h>

#include "source2/tier1/utlvector.h"

namespace panorama {

enum EContextUIPosition : uint8_t {
    k_EContextUIPositionUnset = 0,
    k_EContextUIPositionLeft = 1,
    k_EContextUIPositionTop = 2,
    k_EContextUIPositionRight = 3,
    k_EContextUIPositionBottom = 4,
};

struct ContextUIPositionOrder_t {
    EContextUIPosition m_ePos[4];

    // src: guess - fills unset or duplicate fallback positions (client.dll:0xb53050, 456 B, 3 chunks)
    void FillDefaults();
};

void ContextUIPositionOrder_t::FillDefaults() {
    if (m_ePos[0] == k_EContextUIPositionUnset) {
        m_ePos[0] = k_EContextUIPositionRight;
    }

    if (m_ePos[1] == k_EContextUIPositionUnset || m_ePos[1] == m_ePos[0]) {
        if (m_ePos[0] == k_EContextUIPositionLeft)
            m_ePos[1] = k_EContextUIPositionRight;
        else if (m_ePos[0] == k_EContextUIPositionRight)
            m_ePos[1] = k_EContextUIPositionLeft;
        else if (m_ePos[0] == k_EContextUIPositionTop)
            m_ePos[1] = k_EContextUIPositionBottom;
        else
            m_ePos[1] = k_EContextUIPositionTop;
    }

    if (m_ePos[2] == k_EContextUIPositionUnset || m_ePos[2] == m_ePos[0] || m_ePos[2] == m_ePos[1]) {
        if (m_ePos[0] == k_EContextUIPositionLeft && m_ePos[1] != k_EContextUIPositionRight)
            m_ePos[2] = k_EContextUIPositionRight;
        else if ((m_ePos[0] == k_EContextUIPositionLeft && m_ePos[1] == k_EContextUIPositionRight) ||
                 (m_ePos[0] == k_EContextUIPositionRight && m_ePos[1] == k_EContextUIPositionLeft))
            m_ePos[2] = k_EContextUIPositionBottom;
        else if (m_ePos[0] == k_EContextUIPositionRight && m_ePos[1] != k_EContextUIPositionLeft)
            m_ePos[2] = k_EContextUIPositionLeft;
        else if (m_ePos[0] == k_EContextUIPositionTop && m_ePos[1] != k_EContextUIPositionBottom)
            m_ePos[2] = k_EContextUIPositionBottom;
        else if ((m_ePos[0] == k_EContextUIPositionTop && m_ePos[1] == k_EContextUIPositionBottom) ||
                 (m_ePos[0] == k_EContextUIPositionBottom && m_ePos[1] == k_EContextUIPositionTop))
            m_ePos[2] = k_EContextUIPositionRight;
        else
            m_ePos[2] = k_EContextUIPositionTop;
    }

    if (m_ePos[3] == k_EContextUIPositionUnset || m_ePos[3] == m_ePos[0] ||
        m_ePos[3] == m_ePos[1] || m_ePos[3] == m_ePos[2]) {
        CUtlVector<EContextUIPosition> vecRemaining(0, 4);
        vecRemaining.AddToTail(k_EContextUIPositionLeft);
        vecRemaining.AddToTail(k_EContextUIPositionTop);
        vecRemaining.AddToTail(k_EContextUIPositionRight);
        vecRemaining.AddToTail(k_EContextUIPositionBottom);
        vecRemaining.FindAndFastRemove(m_ePos[0]);
        vecRemaining.FindAndFastRemove(m_ePos[1]);
        vecRemaining.FindAndFastRemove(m_ePos[2]);
        m_ePos[3] = vecRemaining[0];
    }
}

} // namespace panorama
