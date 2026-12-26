#pragma once
// src: RTTI (.?AVCFlexExpresser@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFlexExpresser 0x2890 [1 field], base CBaseFlex 0x838);
//      reads server_entities.h read-only.
// Standalone Source 2 server CFlexExpresser header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

struct CFlexConceptSymbol {
    CFlexConceptSymbol(const char* pszConcept); // src: server.dll:0xbd6f20
    CFlexConceptSymbol(const CFlexConceptSymbol& other) : m_nSymbol(other.m_nSymbol) {}

    uint16_t m_nSymbol; // +0x00
};

struct CFlexConcept {
    CFlexConcept(const char* pszConcept)
        : m_Symbol(pszConcept), m_nHandle(-1) {}
    CFlexConcept(const CFlexConcept& other)
        : m_Symbol(other.m_Symbol), m_nHandle(other.m_nHandle) {}

    CFlexConceptSymbol m_Symbol; // +0x00
    uint16_t m_nAlign;           // +0x02
    int32_t m_nHandle;           // +0x04
};
static_assert(sizeof(CFlexConcept) == 0x08, "CFlexConcept size");

struct CFlexAIResponse {
    CFlexAIResponse();                               // src: server.dll:0xbd3ba0
    ~CFlexAIResponse();                              // src: server.dll:0xbd3d10
    void GetResponse(char* pszBuf, size_t nBufSize); // src: server.dll:0xbd40c0

    uint8_t m_OpaqueResponseData[0x1e8]; // +0x000..+0x1e8 // RULE-EXCEPTION: filler-member, opaque non-schema AI_Response stack buffer
};
static_assert(sizeof(CFlexAIResponse) == 0x1e8, "CFlexAIResponse size");

class CFlexExpresserCore {
public:
    virtual void Ex0();
    virtual void Ex1();
    virtual bool SpeakDispatchResponse(CFlexConcept* pConcept, CFlexAIResponse* pResponse, const char* pszModifiers, void* pFilter); // slot 2 (+0x10)
    virtual void Ex3();
    virtual void OnSpeechFinished(); // slot 4 (+0x20): server.dll:0x943e0e; public SDK name

    void SetModifiers(const char* pszModifiers, CFlexConcept* pConcept, void* pExtra);                                   // src: server.dll:0x7aeea0
    bool FindResponseRaw(CFlexAIResponse* pOut, CFlexConcept* pConcept, const char* pszModifiers);                       // src: server.dll:0x7b0410
    bool FindResponse(CFlexConcept concept, const char* pszModifiers, bool bFlag, void* pOut, void* pFilter);            // src: server.dll:0x7b0630
};

void Server_FlexExpresserBaseThink(CBaseFlex* pSelf); // src: server.dll:0x6f3670

struct datamap_t;
// ---- CFlexCycler (schema server.dll.json: sizeof 0x2878, 11 fields, base CBaseFlex 0x838) ----
// src: RTTI .?AVCFlexCycler@@ (vtable 0xe53b78, 277 slots); SDK genericactor.cpp CFlexCycler; inline constructor in
//      the schema class ops server.dll:0x43bc40
class CFlexCycler : public CBaseFlex {
public:
    static datamap_t m_DataMap; // src: server.dll:0x119f4e8 (the map the recorded data description of CFlexCycler fills; named by its entity class info)
    // guess: body order from the stores after the zeroed m_iszSentence
    CFlexCycler() {
        m_sentence = 0;
        m_hCurrLayerSequence = 0;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    // own slots 275, 276 (CBaseFlex has 275 slots, server_entities.h)
    virtual void FeSlot275(); virtual void FeSlot276();

    float m_flextime;                             // +0x838
    int32_t m_flexnum;                            // +0x83c guess: SDK LocalFlexController_t m_flexnum (not in the schema)
    float m_flextarget[2048];                     // +0x840
    float m_blinktime;                            // +0x2840
    float m_looktime;                             // +0x2844
    Vector m_lookTarget;                          // +0x2848
    float m_speaktime;                            // +0x2854
    int32_t m_istalking;                          // +0x2858
    int32_t m_phoneme;                            // +0x285c
    int32_t m_hCurrLayerSequence;                 // +0x2860
    CUtlSymbolLarge m_iszSentence = { nullptr };  // +0x2868
    int32_t m_sentence;                           // +0x2870
};
static_assert(offsetof(CFlexCycler, m_blinktime) == 0x2840, "CFlexCycler::m_blinktime");
static_assert(offsetof(CFlexCycler, m_iszSentence) == 0x2868, "CFlexCycler::m_iszSentence");
static_assert(sizeof(CFlexCycler) == 0x2878, "CFlexCycler size");

// ---- CFlexExpresserShim (schema server.dll.json: sizeof 0x2880, 1 field, base CFlexCycler) ----
// src: RTTI .?AVCFlexExpresserShim@@ (vtable 0xe6b498, 277 slots); SDK flex_expresser.h
class CFlexExpresserShim : public CFlexCycler {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CFlexExpresserCore* m_pExpresser; // +0x2878
};
static_assert(offsetof(CFlexExpresserShim, m_pExpresser) == 0x2878, "CFlexExpresserShim::m_pExpresser");
static_assert(sizeof(CFlexExpresserShim) == 0x2880, "CFlexExpresserShim size");

// src: RTTI .?AVCAI_ExpresserSink@@ (secondary vtable of CFlexExpresser 0xe6bd48 at +0x2880, 4 slots); SDK
//      ai_speech.h names three of them
class CAI_ExpresserSink {
public:
    virtual void OnSpokeConcept();   // guess: SDK name, slot order not evidenced
    virtual void OnStartSpeaking();  // guess: SDK name
    virtual bool UseSemaphore();     // guess: SDK name
    virtual void ExpresserSinkSlot3(); // guess: fourth slot, no caller named
};

// src: RTTI base name `CAI_ExpresserHost<>` between CFlexExpresser and CFlexExpresserShim; SDK ai_speech.h
template <class BASE_NPC>
class CAI_ExpresserHost : public BASE_NPC, public CAI_ExpresserSink {};

// ---- CFlexExpresser (schema server.dll.json: sizeof 0x2890, 1 field, base CFlexExpresserShim 0x2880) ----
class CFlexExpresser : public CAI_ExpresserHost<CFlexExpresserShim> {
public:
    // src: schema class ops server.dll:0x44e950 (inline constructor); SDK flex_expresser.cpp
    CFlexExpresser() {
        m_pExpresser = nullptr;
        m_flThenAnyMaxDist = 0;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    // own slots from 277 (CFlexCycler has 277 slots)
    virtual void FeSlot277();

    virtual bool SpeakConceptInternal(CFlexConcept concept, const char* pszModifiers, char* pszOutResponseChosen, size_t nBufSize, void* pFilter); // slot 278 (+0x8b0)

    void Think();                                                                                                                // server.dll:0x44e500 (100 B)
    bool SpeakRaw(CFlexConcept* pConcept, const char* pszModifiers, char* pszOutResponseChosen, size_t nBufSize, void* pFilter); // server.dll:0x44f570 (253 B)
    bool FindResponse(CFlexConcept concept, const char* pszModifiers, bool bFlag, void* pOut, void* pFilter);                    // server.dll:0x44f7c0 (61 B)
    bool SpeakConcept(const char* pszConcept);                                                                                   // server.dll:0x44f840 (68 B)

    float m_flThenAnyMaxDist;                   // +0x2888
};
static_assert(offsetof(CFlexExpresser, m_pExpresser) == 0x2878, "CFlexExpresser::m_pExpresser");
static_assert(offsetof(CFlexExpresser, m_flThenAnyMaxDist) == 0x2888, "CFlexExpresser::m_flThenAnyMaxDist");
static_assert(sizeof(CFlexExpresser) == 0x2890, "CFlexExpresser size");
