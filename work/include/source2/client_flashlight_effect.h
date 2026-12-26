#pragma once
// src: public Source SDK (Alien Swarm) game/client/flashlighteffect.h, CFlashlightEffectManager; client.dll:0x7dcee0, 0x7dc430.
#include "client_countdown_timer.h"

class CFlashlightEffect {
public:
    virtual void Unk_0(); // slot 0 (+0x00)
    virtual ~CFlashlightEffect(); // slot 1 (+0x08): client.dll:0x7dcfe8
};

class CFlashlightEffectManager {
public:
    CFlashlightEffectManager()
        : m_pFlashlightEffect(nullptr), m_pFlashlightTextureName(nullptr), m_nFlashlightEntIndex(-1), m_flFov(0.0f), m_flFarZ(0.0f),
          m_flLinearAtten(0.0f), m_nMuzzleFlashFrameCountdown(0), m_flMuzzleFlashBrightness(1.0f), m_bFlashlightOn(false),
          m_nFXComputeFrame(-1), m_bFlashlightOnOverride(false) {}

    void TurnOffFlashlight() {
        m_pFlashlightTextureName = nullptr;
        m_bFlashlightOn = false;
        if (m_bFlashlightOnOverride) {
            return;
        }
        if (m_nMuzzleFlashFrameCountdown >= 1) {
            return;
        }
        delete m_pFlashlightEffect;
        m_pFlashlightEffect = nullptr;
        m_muzzleFlashTimer.Invalidate();
    }

private:
    CFlashlightEffect* m_pFlashlightEffect; // +0x00
    const char* m_pFlashlightTextureName;   // +0x08
    int m_nFlashlightEntIndex;              // +0x10
    float m_flFov;                          // +0x14
    float m_flFarZ;                         // +0x18
    float m_flLinearAtten;                  // +0x1c
    int m_nMuzzleFlashFrameCountdown;       // +0x20
    CountdownTimer m_muzzleFlashTimer;      // +0x28
    float m_flMuzzleFlashBrightness;        // +0x38
    float m_flUnknown3c;                    // +0x3c guess: type; no constructor sets it and nothing in client.dll reads it by address
    bool m_bFlashlightOn;                   // +0x40 (client.dll:0x7dcfca)
    int m_nFXComputeFrame;                  // +0x44
    bool m_bFlashlightOnOverride;           // +0x48
};
static_assert(sizeof(CFlashlightEffectManager) == 0x50, "CFlashlightEffectManager size");
