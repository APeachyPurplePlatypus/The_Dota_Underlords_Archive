// The script functions for the attributes of an entity, bound in the script description of CBaseEntity (server.dll:0x427f00):
// server.dll:0x435ea0 (98 B) str "ScriptHasAttribute", 0x435d00 (98 B) str "ScriptDeleteAttribute",
// 0x4361a0 (114 B) str "ScriptGetAttributeIntValue", 0x436220 (228 B) str "ScriptSetAttributeIntValue",
// 0x436460 (114 B) str "ScriptGetAttributeFloatValue", 0x4364e0 (236 B) str "ScriptSetAttributeFloatValue"
// guess: written as free functions; the shipped ones are members of CBaseEntity, whose shared header does not declare them yet.
#include "source2/entity_common.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/saverestore_ops_p20.h"

// guess: names
bool EntityHasAttribute(CEntityInstance* pEntity, CUtlStringToken name);                          // src: server.dll:0x435d70
void EntityDeleteAttribute(CEntityInstance* pEntity, CUtlStringToken name);                       // src: server.dll:0x435c00
int EntityGetAttributeIntValue(CEntityInstance* pEntity, CUtlStringToken name, int nDefault);     // src: server.dll:0x436060
float EntityGetAttributeFloatValue(CEntityInstance* pEntity, CUtlStringToken name, float flDefault); // src: server.dll:0x436310

// guess: names. A key is the low 27 bits of the token and the type of the value above them.
enum : uint32_t {
    ATTRIBUTE_KEY_TOKEN_MASK = 0x07ffffff,
    ATTRIBUTE_KEY_TYPE_INT = 0u << 27,
    ATTRIBUTE_KEY_TYPE_FLOAT = 1u << 27,
};

// src: public Source 2 SDK tier1/utlstringtoken.h MakeStringToken, here with the token at 0 from the start. The form with an else
// (interfaces/istringtokensystem.h) gives other code in the four functions that use this one; the two setters have it.
static CUtlStringToken AttributeToken(const char* pszName) {
    enum { STRINGTOKEN_MURMURHASH_SEED = 0x31415926 };
    CUtlStringToken token;
    token.m_nHashCode = 0;
    if (pszName && *pszName) {
        token.m_nHashCode = SoftbodyMurmurHash2LowerCase(pszName, STRINGTOKEN_MURMURHASH_SEED);
        if (g_bSoftbodyRegisterStringTokens)
            RegisterStringToken(token.m_nHashCode, pszName, 0, true);
    }
    return token;
}

static CAttributeDictList& AttributesOf(CEntityInstance* pEntity) {
    CAttrDictEntityOwner* pOwner = reinterpret_cast<CAttrDictEntityOwner*>(pEntity->m_pEntity);
    if (!pOwner->m_pAttrDict)
        pOwner->m_pAttrDict = new CAttributeDict();
    return pOwner->m_pAttrDict->m_List;
}

bool ScriptHasAttribute(CEntityInstance* pEntity, const char* pName) {
    return EntityHasAttribute(pEntity, AttributeToken(pName));
}

void ScriptDeleteAttribute(CEntityInstance* pEntity, const char* pName) {
    EntityDeleteAttribute(pEntity, AttributeToken(pName));
}

int ScriptGetAttributeIntValue(CEntityInstance* pEntity, const char* pName, int nDefault) {
    return EntityGetAttributeIntValue(pEntity, AttributeToken(pName), nDefault);
}

float ScriptGetAttributeFloatValue(CEntityInstance* pEntity, const char* pName, float flDefault) {
    return EntityGetAttributeFloatValue(pEntity, AttributeToken(pName), flDefault);
}

void ScriptSetAttributeIntValue(CEntityInstance* pEntity, const char* pName, int nValue) {
    CUtlStringToken name = MakeStringToken(pName);
    AttributesOf(pEntity).SetAttribute((name.m_nHashCode & ATTRIBUTE_KEY_TOKEN_MASK) | ATTRIBUTE_KEY_TYPE_INT, nValue, nullptr);
}

// guess: name. The value of an attribute, stored as its bits.
union AttributeValue_t {
    float m_flValue;
    uint32_t m_nBits;
};

void ScriptSetAttributeFloatValue(CEntityInstance* pEntity, const char* pName, float flValue) {
    CUtlStringToken name = MakeStringToken(pName);
    CAttributeDictList& attributes = AttributesOf(pEntity);
    uint32_t nKey = name.m_nHashCode & ATTRIBUTE_KEY_TOKEN_MASK;
    AttributeValue_t value;
    value.m_flValue = flValue;
    attributes.SetAttribute(nKey | ATTRIBUTE_KEY_TYPE_FLOAT, value.m_nBits, nullptr);
}
