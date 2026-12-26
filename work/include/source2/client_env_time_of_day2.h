#pragma once
// src: schema (work/schemas/client.dll.json: C_EnvTimeOfDay2 0x2020, base C_BaseEntity; outputs m_OnSunrise +0x4d8 ...);
//      str "C_EnvTimeOfDay2" / "Time Of Day Entity" / `...\src\game\shared\env_time_of_day2.cpp`;
//      class description builder client.dll:0x27c390.
#include "tod_previewer.h"
#include "entity_io.h"
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class CSceneObject;
struct CCommandContext;
struct CCommand;
class ISchemaSystemTypeScope;

struct CUtlStringToken;

class C_EnvTimeOfDay2 : public C_BaseEntity {
public:
    C_EnvTimeOfDay2(); // src: client.dll:0x27c730 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    // src: script binding names "GetFloat" / "GetVector" (stored field types: string token + default -> value)
    float GetFloat(CUtlStringToken tok, float flDefault);          // client.dll:0x277c50
    Vector GetVector(CUtlStringToken tok, const Vector& vDefault); // client.dll:0x277c90

    bool v116(int slot) override; // src: guess - slot 116, client.dll:0x27d280
    void v009() override;
    void InputRunCommand(inputdata_t& inputdata);                                       // src: str (data description), client.dll:0x27d1b0
    void RunTimeOfDayCommand(const CCommandContext& context, const CCommand& args); // src: str, client.dll:0x27ceb0

    static C_EnvTimeOfDay2* sm_pTimeOfDay; // src: schema, client.dll:0x1181c48

    CEntityIOOutput m_OnSunrise;
    CEntityIOOutput m_OnSunset;
    CEntityIOOutput m_OnDayBegin;
    CEntityIOOutput m_OnDayEnd;
    CEntityIOOutput m_OnNightBegin;
    CEntityIOOutput m_OnNightEnd;
    CEntityIOOutput m_OnDuskBegin;
    CEntityIOOutput m_OnDuskEnd;
    CEntityIOOutput m_OnDawnBegin;
    CEntityIOOutput m_OnDawnEnd;
    CEntityIOOutput m_OnMidDay;
    CEntityIOOutput m_OnMidNight;
    CTimeOfDayDynamicKeys m_DynamicKeys;
    CTimeOfDayDynamicValuesVector m_DynamicValues;
    // src: guess - client constructor and callback 0x282260.
    float m_flTimeLastUpdate;
    struct HSCRIPT__* m_hScriptScope; // +0x1158 guess: name; the scope RunTimeOfDayCommand searches (client.dll:0x27ceb0)
    void* m_pUnk1160;                 // no use known
    int m_nSkyState;
    alignas(16) CTimeOfDayStaticBlock m_Static;
    void* m_pCurrentKey;
    CTimeOfDayDynamicValues m_CachedValues[9];
    float m_flCachedTime;
    // Constructor 0x27ca72 clears the pair. Callback 0x282260 uses [slot] and [slot+1], so only slot 0 fits.
    CSceneObject* m_pSkySceneObjects[2];
};
static_assert(offsetof(C_EnvTimeOfDay2, m_DynamicValues) == 0x740, "dynamic values");
static_assert(offsetof(C_EnvTimeOfDay2, m_flTimeLastUpdate) == 0x1150, "last update");
static_assert(offsetof(C_EnvTimeOfDay2, m_CachedValues) == 0x1628, "cached values");
static_assert(offsetof(C_EnvTimeOfDay2, m_flCachedTime) == 0x2000, "cached time");
static_assert(offsetof(C_EnvTimeOfDay2, m_pSkySceneObjects) == 0x2008, "sky object pair");
static_assert(sizeof(C_EnvTimeOfDay2) == 0x2020, "schema size");

extern void UpdateSkyObjects(CSceneObject*&, CSceneObject*&, CTimeOfDayDynamicKeys&,
                             CTimeOfDayDynamicValues&, void*); // client.dll:0x278310
