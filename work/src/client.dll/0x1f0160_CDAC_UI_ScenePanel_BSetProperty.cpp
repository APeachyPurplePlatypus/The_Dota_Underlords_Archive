#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_dac_portrait_world_renderer.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/panorama_style_opacitymask.h"

// src: RTTI CDAC_UI_ScenePanel, slot 26. Property names from client.dll:0x1f0160.
bool CDAC_UI_ScenePanel::BSetProperty(panorama::CPanoramaSymbol name, const char* value)
{
    using panorama::CPanoramaSymbol;
    static const CPanoramaSymbol map("map");
    static const CPanoramaSymbol renderDeferred("renderdeferred");
    static const CPanoramaSymbol antialias("antialias");
    static const CPanoramaSymbol camera("camera");
    static const CPanoramaSymbol renderShadows("rendershadows");
    static const CPanoramaSymbol renderBatch("renderbatch");
    static const CPanoramaSymbol clearDepth("cleardepth");
    static const CPanoramaSymbol particleOnly("particleonly");
    static const CPanoramaSymbol glowSize("glowsize");
    static const CPanoramaSymbol loadMapInLowQuality("loadmapinlowquality");
    static const CPanoramaSymbol holdFrameInLowQuality("holdframeinlowquality");
    static const CPanoramaSymbol squarePixels("squarepixels");
    static const CPanoramaSymbol orthoCam("orthocam");
    static const CPanoramaSymbol shadowDepthBias("shadowdepthbias");
    static const CPanoramaSymbol shadowSlopeScaleDepthBias("shadowslopescaledepthbias");
    static const CPanoramaSymbol forceHighLOD("forcehighlod");

    if (name == map) {
        SetMap(value);
        return true;
    }
    if (name == renderDeferred) {
        if (!ParseBoolString(value, &m_pRenderer->m_bRenderDeferred))
            return false;
        return true;
    }
    if (name == renderShadows) {
        if (!ParseBoolString(value, &m_pRenderer->m_bRenderShadows))
            return false;
        return true;
    }
    if (name == renderBatch) {
        if (!value || !*value)
            return false;
        m_nRenderBatchHash = MakeStringToken(value).m_nHashCode;
        return true;
    }
    if (name == camera) {
        m_sCameraName = value;
        OnSceneLoaded();
        return true;
    }
    if (name == clearDepth) {
        if (!ParseBoolString(value, &m_pRenderer->m_bClearDepth))
            return false;
        return true;
    }
    if (name == glowSize) {
        if (!panorama::BParseStyleFloat(&m_pRenderer->m_flGlowSize, value, nullptr))
            return false;
        return true;
    }
    if (name == particleOnly) {
        if (!ParseBoolString(value, &m_pRenderer->m_bParticleOnly))
            return false;
        return true;
    }
    if (name == loadMapInLowQuality) {
        if (!ParseBoolString(value, &m_bLoadMapInLowQuality))
            return false;
        return true;
    }
    if (name == holdFrameInLowQuality) {
        if (!ParseBoolString(value, &m_bHoldFrameInLowQuality))
            return false;
        return true;
    }
    if (name == squarePixels) {
        if (!ParseBoolString(value, &m_bSquarePixels))
            return false;
        return true;
    }
    if (name == orthoCam) {
        if (!ParseBoolString(value, &m_bOrthoCam))
            return false;
        return true;
    }
    if (name == shadowDepthBias) {
        if (!panorama::BParseStyleFloat(&m_pRenderer->m_flShadowDepthBias, value, nullptr))
            return false;
        return true;
    }
    if (name == shadowSlopeScaleDepthBias) {
        if (!panorama::BParseStyleFloat(&m_pRenderer->m_flShadowSlopeScaleDepthBias, value, nullptr))
            return false;
        return true;
    }
    if (name == forceHighLOD) {
        if (!ParseBoolString(value, &m_pRenderer->m_bForceHighLOD))
            return false;
        return true;
    }
    if (name == antialias) {
        if (!ParseBoolString(value, &m_pRenderer->m_bAntialias))
            return false;
        UIPanel()->SetNeedsIntermediateTexture(m_pRenderer->m_bAntialias);
        return true;
    }
    return CRenderPanel::BSetProperty(name, value);
}
