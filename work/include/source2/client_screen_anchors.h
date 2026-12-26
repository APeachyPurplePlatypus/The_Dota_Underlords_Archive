#pragma once
// src: str "s_ScreenAnchorNameVector" (client.dll:0xc6fe90 destroys it); client.dll:0x869ef0 (fills one entry), 0x64df00 (reads bValid).
// A screen anchor binds the particle control points of the world to a panel: the bounds of the panel in the world, one entry per name.
// A particle system stores the id of an anchor (index + 1) in its definition.

#include "mathlib/vector.h"
#include "panorama/panorama_types.h"
#include "particleslib_p12.h"
#include "tier1/utlvector.h"

// guess: every member name
struct ScreenAnchor_t {
    CPanelHandle m_hPanel;           // +0x00
    Vector m_vecMins;                 // +0x08
    Vector m_vecMaxs;                 // +0x14
    bool m_bValid;                    // +0x20 the panel exists and is visible
};
static_assert(sizeof(ScreenAnchor_t) == 0x24, "ScreenAnchor_t size");

extern CUtlVector<ScreenAnchor_t> g_ScreenAnchors; // src: client.dll:0x115d248

void UpdateScreenAnchor(int nAnchor); // src: client.dll:0x869ef0; guess: name

// guess: name and parameters of slot 103 (client.dll:0x64e079 passes 64 and a buffer of 64 ids and takes a count).
class IParticleCollectionAnchors : public IParticleCollectionColor {
public:
    virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0; virtual void v61() = 0;
    virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0;
    virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0;
    virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0; virtual void v80() = 0; virtual void v81() = 0;
    virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0;
    virtual void v87() = 0;
    virtual void SetShouldDraw(bool bDraw) = 0; // slot 88 (+0x2c0), client.dll:0xbc66f6
    virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0;
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0;
    virtual void v99() = 0; virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0;
    virtual int GetScreenAnchors(int nMaxAnchors, uint64_t* pAnchors) = 0; // slot 103 (+0x338)
};

class CNewParticleEffectAnchors : public CNewParticleEffect {
public:
    void SetHidden(bool bHidden); // src: client.dll:0xbc66e0 (bit 0 of +0x31, then slot 88 of the collection); guess: name

    int GetScreenAnchors(int nMaxAnchors, uint64_t* pAnchors) {
        return static_cast<IParticleCollectionAnchors*>(m_pCollection)->GetScreenAnchors(nMaxAnchors, pAnchors);
    }
};
