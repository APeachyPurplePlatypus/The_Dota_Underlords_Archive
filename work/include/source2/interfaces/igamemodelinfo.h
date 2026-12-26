#pragma once
// src: the import table entry "GameModelInfoClient001" (module "host", client.dll:0x819550) and its class CGameModelInfoClient
//      (RTTI, vtable host.dll:0x33d730, 27 slots); g_pModelInfo = client.dll:0x118e7e0.
// Every slot was read in host.dll. The names are the ones of the public Source SDK IVModelInfo, whose order the slots keep.
// guess: slots 13 and 20 have a body but no caller that proves the name.

#include "../resource_strong_handle.h"
#include "iapp_system.h"

class Vector;
class QAngle;
class CGameTrace;
class CModel;
struct InfoForResourceTypeCModel;
typedef CWeakHandle<InfoForResourceTypeCModel> HModel;

// public SDK modtype_t
enum modtype_t {
    mod_bad = 0,
    mod_studio = 1, // GetModelType always gives this (host.dll:0x1e5bd0); the sprite and brush types are gone
};

class IGameModelInfo : public IAppSystem {
public:
    virtual ~IGameModelInfo() = 0;                                                               // slot 11 (+0x58) host.dll:0x1e5ef0
    virtual HModel FindOrLoadModel(const char* pszName) = 0;                                      // slot 12 (+0x60) host.dll:0x1e5a60
    virtual bool IsModelLoaded(HModel hModel) = 0;                                                // slot 13 (+0x68) host.dll:0x1e5b10 // src: guess - name
    virtual bool GetModelName(HModel hModel, char* pszName, int nSize) = 0;                       // slot 14 (+0x70) host.dll:0x1e5b80
    virtual void GetModelRenderBounds(HModel hModel, Vector& mins, Vector& maxs) = 0;             // slot 15 (+0x78) host.dll:0x1e5c50
    virtual void GetModelBounds(HModel hModel, Vector& mins, Vector& maxs) = 0;                   // slot 16 (+0x80) host.dll:0x1e5cf0
    virtual int GetModelFrameCount(HModel hModel) = 0;                                            // slot 17 (+0x88) host.dll:0x1e5bd0
    virtual int GetModelType(HModel hModel) = 0;                                                  // slot 18 (+0x90) host.dll:0x1e5bd0
    virtual bool IsTranslucent(HModel hModel) = 0;                                                // slot 19 (+0x98) host.dll:0x1e5d30
    virtual bool IsTranslucentTwoPass(HModel hModel) = 0;                                         // slot 20 (+0xa0) host.dll:0x1e5d50 // src: guess - name
    virtual void ModelInfoSlot21() = 0;                                                           // slot 21 (+0xa8) empty
    virtual float GetModelRadius(HModel hModel) = 0;                                              // slot 22 (+0xb0) host.dll:0x1e5be0
    virtual void GetModelMaterialColorAndLighting(HModel hModel, const Vector& origin, const QAngle& angles, CGameTrace* pTrace,
                                                  Vector& lighting, Vector& matColor) = 0;        // slot 23 (+0xb8) host.dll:0x1e5ed0
    virtual void SetLevelScreenFadeRange(float flMinSize, float flMaxSize) = 0;                   // slot 24 (+0xc0) host.dll:0x1e5e60
    virtual void GetLevelScreenFadeRange(float* pMinArea, float* pMaxArea) const = 0;             // slot 25 (+0xc8) host.dll:0x1e5e90
    virtual void SetViewScreenFadeRange(float flMinSize, float flMaxSize) = 0;                    // slot 26 (+0xd0) host.dll:0x1e5ea0
};

extern IGameModelInfo* g_pModelInfo; // src: client.dll:0x118e7e0
