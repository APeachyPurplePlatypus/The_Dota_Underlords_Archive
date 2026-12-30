// src: RTTI (.?AVCTexturePanel@@, vtable client.dll:0xcd5168, slot 3 Paint @ client.dll:0xb848f0).
// CTexturePanel::Paint (client.dll:0xb848f0, 694 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>

#include "source2/client_panorama_html.h"
#include "source2/panorama/iuirenderengine.h"

// client.dll:0xb848f0 (694 B)
void CTexturePanel::Paint() {
    if (m_pParentHTML->m_pTexture != nullptr && m_pParentHTML->m_nTextureID >= 0) {
        float flX = floorf(m_pParentHTML->m_ScrollHoriz.m_flOffset);
        float flY = floorf(m_pParentHTML->m_ScrollVert.m_flOffset);

        Color color(0, 0, 0, 255);
        AccessRenderingEngine()->DrawSolidRect(
            flX,
            flY,
            flX + static_cast<float>(m_pParentHTML->m_nViewportWidth),
            flY + static_cast<float>(m_pParentHTML->m_nViewportHeight),
            color,
            false);

        AccessRenderingEngine()->DrawTexturedRectByID(
            m_pParentHTML->m_pTexture,
            0,
            m_pParentHTML->m_nTextureID,
            flX,
            flY,
            flX + static_cast<float>(m_pParentHTML->m_nTextureWidth),
            flY + static_cast<float>(m_pParentHTML->m_nTextureHeight),
            0.0f, 0.0f, 1.0f, 1.0f);
    }

    if (m_pParentHTML->m_bShowPopup && m_pParentHTML->m_pPopupTexture != nullptr) {
        if (m_pParentHTML->m_PopupImageBuffer.TellPut() > 0 &&
            m_pParentHTML->m_pPopupTexture->BCanUploadTexture()) {
            m_pParentHTML->m_nPopupTextureID = m_pParentHTML->m_pPopupTexture->UploadTextureData(
                m_pParentHTML->m_PopupImageBuffer.Base());
            m_pParentHTML->m_PopupImageBuffer.Clear();
        }

        if (m_pParentHTML->m_nPopupTextureID >= 0) {
            float flPopX = static_cast<float>(m_pParentHTML->m_nPopupX);
            float flPopY = static_cast<float>(m_pParentHTML->m_nPopupY);

            AccessRenderingEngine()->DrawTexturedRectByID(
                m_pParentHTML->m_pPopupTexture,
                0,
                m_pParentHTML->m_nPopupTextureID,
                flPopX,
                flPopY,
                flPopX + static_cast<float>(m_pParentHTML->m_nPopupWidth),
                flPopY + static_cast<float>(m_pParentHTML->m_nPopupHeight),
                0.0f, 0.0f, 1.0f, 1.0f);
        }
    }
}
