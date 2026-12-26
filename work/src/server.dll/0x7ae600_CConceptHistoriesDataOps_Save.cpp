// src: RTTI .?AVCConceptHistoriesDataOps@@ : CDefSaveRestoreOps, slot 0; public Source SDK game/server/ai_speech.cpp
// CConceptHistoriesDataOps::Save (0x7ae600, 257 B)
#include "../../include/source2/tier1/utldict.h"

struct datamap_t;
struct typedescription_t;

// src: public Source SDK saverestoretypes.h ISave; only the slots called here have a name
class ISave {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual int WriteAll(const void* pLeafObject, datamap_t* pLeafMap) = 0; // slot 5 (+0x28)
    virtual void Slot06() = 0;
    virtual void StartBlock() = 0; // slot 7 (+0x38)
    virtual void Slot08() = 0;
    virtual void EndBlock() = 0; // slot 9 (+0x48)
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0;
    virtual void WriteInt(const int* value, int count = 1) = 0; // slot 13 (+0x68)
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
    virtual void WriteBool(const bool* value, int count = 1) = 0; // slot 21 (+0xa8)
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void WriteString(const char* pszFieldName, const char* pszValue) = 0; // slot 30 (+0xf0)
};

struct typedescription_t {
    int fieldType;         // +0x00
    const char* fieldName; // +0x08
};

struct SaveRestoreFieldInfo_t { // public SDK
    void* pField;
    void* pOwner;
    typedescription_t* pTypeDesc;
};

// public SDK
template <class T>
inline int SaveObject(ISave* pSave, const T* pObject) { return pSave->WriteAll(pObject, &T::m_DataMap); }

struct AI_Response { // public SDK name
    static datamap_t m_DataMap; // src: server.dll:0x1136500
    bool IsEmpty() const { return !m_bFilled; }

    uint8_t m_Opaque0;               // +0x000 // RULE-EXCEPTION: filler-member, response type, not read here
    bool m_bFilled;                  // +0x001 guess: name
    uint8_t m_Opaque2[0x1ee];        // +0x002 // RULE-EXCEPTION: filler-member, state that is not read here
};

struct ConceptHistory_t { // public SDK
    static datamap_t m_DataMap; // src: server.dll:0x118c920 (server.dll:0x65570)

    float timeSpoken;                 // +0x000
    alignas(8) AI_Response m_response; // +0x008
};
static_assert(sizeof(ConceptHistory_t) == 0x1f8, "ConceptHistory_t size");

class CConceptHistoriesDataOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave);
};

// server.dll:0x7ae600
void CConceptHistoriesDataOps::Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) {
    CUtlDict<ConceptHistory_t, int>* ch = static_cast<CUtlDict<ConceptHistory_t, int>*>(fieldInfo.pField);
    int count = ch->m_Elements.Count();
    pSave->WriteInt(&count);
    for (int i = 0; i < count; i++) {
        ConceptHistory_t* pHistory = &ch->m_Elements[i];
        pSave->StartBlock();
        pSave->WriteString(fieldInfo.pTypeDesc->fieldName, ch->m_Elements.Key(i));
        SaveObject(pSave, pHistory);
        bool hasresponse = !pHistory->m_response.IsEmpty() ? true : false;
        pSave->WriteBool(&hasresponse);
        if (hasresponse)
            SaveObject(pSave, &pHistory->m_response);
        pSave->EndBlock();
    }
}
