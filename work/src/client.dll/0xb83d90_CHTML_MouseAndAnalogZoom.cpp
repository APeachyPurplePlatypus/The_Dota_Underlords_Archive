// src: RTTI (.?AVCHTML@panorama@@, vtable client.dll:0xcd4b68 slot 19 OnMouseMove);
//      imp:tier0.dll!Plat_FloatTime; CRT _copysign.
// panorama::CHTML mouse panning and gamepad analog zoom:
//   CHTML::OnMouseMove (client.dll:0xb83d90, 823 B, 7 chunks)
//   CHTML::AnalogMoveCursor (client.dll:0xb84e50, 587 B, 5 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>
#include <math.h>

#include "source2/client_panorama_html.h"
#include "source2/panorama/iuiwindow.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime

namespace panorama {

// client.dll:0xb83d90 (823 B, 7 chunks)
void CHTML::OnMouseMove(float flX, float flY) {
    if (m_pPanel->GetParentWindow()->UIWindowInput()->GetMouseCapturePanel() != UIPanel()) {
        IUIPanel* pCapture = m_pPanel->GetParentWindow()->UIWindowInput()->GetMouseCapturePanel();
        CPanel2D* pCaptureClient = pCapture ? static_cast<CPanel2D*>(pCapture->ClientPtr()) : nullptr;
        if (!m_pPanel->IsDescendantOf(pCaptureClient ? pCaptureClient->m_pPanel : nullptr))
            return;
    }
    if (m_flIgnoreInputUntil + 2.0 >= Plat_FloatTime())
        return;
    if (flX <= 0.0f || flY <= 0.0f)
        return;

    if (m_bMousePanning) {
        float flDX = flX - m_flPanStartX;
        float flDY = flY - m_flPanStartY;
        float flMaxX = static_cast<float>(m_nDesiredHeight / 8);
        if (flDX < flMaxX) {
            float t = flDX / flMaxX;
            float u = 1.0f - t;
            float t2 = t * t;
            float u2 = u * u;
            float u3 = u2 * u;
            float t3 = t2 * t;
            float c1 = u2 * 3.0f * t;
            float c2 = t2 * u * 3.0f;
            float flScale = c1 * m_PanCurve[1].m_flY + u3 * m_PanCurve[0].m_flY;
            flScale += c2 * m_PanCurve[2].m_flY;
            flScale += t3 * m_PanCurve[3].m_flY;
            if (flScale < 0.0f)
                flScale = 0.0f;
            if (flScale > 1.0f)
                flScale = 1.0f;
            flDX *= flScale;
        }
        float flMaxY = static_cast<float>(m_nDesiredWidth / 8);
        if (flDY < flMaxY) {
            float t = flDY / flMaxY;
            float u = 1.0f - t;
            float t2 = t * t;
            float u2 = u * u;
            float u3 = u2 * u;
            float t3 = t2 * t;
            float c1 = u2 * 3.0f * t;
            float c2 = t2 * u * 3.0f;
            float flScale = c1 * m_PanCurve[1].m_flY + u3 * m_PanCurve[0].m_flY;
            flScale += c2 * m_PanCurve[2].m_flY;
            flScale += t3 * m_PanCurve[3].m_flY;
            if (flScale < 0.0f)
                flScale = 0.0f;
            if (flScale > 1.0f)
                flScale = 1.0f;
            flDY *= flScale;
        }
        if (fabsf(flDX) > 5.0f) {
            float flStep = flDX * -0.2f;
            if (flStep < -10.0f)
                flStep = -10.0f;
            if (flStep > 10.0f)
                flStep = 10.0f;
            m_bMouseDown = true;
            ScrollBy(true, -flStep, 0.0f, false, nullptr);
        }
        if (fabsf(flDY) > 5.0f) {
            float flStep = flDY * -0.2f;
            if (flStep < -10.0f)
                flStep = -10.0f;
            if (flStep > 10.0f)
                flStep = 10.0f;
            m_bMouseDown = true;
            ScrollBy(false, -flStep, 0.0f, false, nullptr);
        }
    } else if (flX != m_flMouseX || flY != m_flMouseY) {
        SendMouseMove(flX, flY);
    }
}

// client.dll:0xb84e50 (587 B, 5 chunks)
void CHTML::AnalogMoveCursor(float flX, float flY, float flDeadZone) {
    if (fabsf(flX) <= flDeadZone && fabsf(flY) <= flDeadZone) {
        m_flAnalogZoomStartTime = 0.0;
        return;
    }
    double flNow = Plat_FloatTime();
    double flElapsed = 0.0;
    if (m_flAnalogZoomStartTime > 0.0 && m_flAnalogZoomStartTime <= flNow) {
        flElapsed = flNow - m_flAnalogZoomStartTime;
    } else {
        m_flAnalogZoomStartTime = flNow;
    }
    float flAxis = (fabsf(flX) > fabsf(flY)) ? flX : flY;
    float flDelta = static_cast<float>(_copysign(0.02f, flAxis));
    if (flElapsed > 0.0 && flElapsed < 0.5) {
        float t = static_cast<float>(flElapsed * 2.0);
        float u = 1.0f - t;
        float u2 = u * u;
        float t2 = t * t;
        float u3 = u2 * u;
        float t3 = t2 * t;
        float c1 = u2 * 3.0f * t;
        float c2 = t2 * u * 3.0f;
        float flScale = c1 * m_ZoomCurve[1].m_flY + u3 * m_ZoomCurve[0].m_flY;
        flScale += c2 * m_ZoomCurve[2].m_flY;
        flScale += t3 * m_ZoomCurve[3].m_flY;
        flDelta *= flScale;
    }
    if (flDelta != 0.0f) {
        if (!m_bZoomPending && fabsf(flDelta) >= 0.005f) {
            float flOldZoom = m_flZoom;
            float flNewZoom = flOldZoom + flDelta;
            if (flNewZoom < 0.8f)
                flNewZoom = 0.8f;
            if (flNewZoom > 2.0f)
                flNewZoom = 2.0f;
            if (flNewZoom != flOldZoom) {
                float flZoomX = m_flMouseX - m_ScrollHoriz.m_flOffset;
                float flZoomY = m_flMouseY - m_ScrollVert.m_flOffset;
                m_bZoomPending = true;
                if (g_pHTMLUIEngine->GetHTMLSurface()) {
                    g_pHTMLUIEngine->GetHTMLSurface()->SetPageScaleFactor(
                        m_unBrowserHandle,
                        flNewZoom,
                        static_cast<int>(flZoomX),
                        static_cast<int>(flZoomY));
                }
            }
        }
    }
}

} // namespace panorama
