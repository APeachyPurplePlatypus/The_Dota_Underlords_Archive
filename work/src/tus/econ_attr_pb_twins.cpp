// Authentic PB_INLINE 2-DLL Twin Sweep (10 rows across server.dll + client.dll, 2,902 B):
//  - CSchemaAttributeType_String::InitializeNewEconAttributeValue                (server:0x9c9400 / client:0x91f2c0, 196 B x2)
//  - CSchemaAttributeType_String::AppendAttribute                                (server:0x9cde80 / client:0x925220, 369 B x2)
//  - CSchemaAttributeType_DynamicRecipeComponent::InitializeNewEconAttributeValue (server:0x9c9260 / client:0x91f120, 215 B x2)
//  - CSchemaAttributeType_DynamicRecipeComponent::BConvertStringToEconAttributeValue (server:0x9c9030 / client:0x91eef0, 443 B x2)
//  - CSchemaAttributeType_DynamicRecipeComponent::AppendAttribute                (server:0x9ce030 / client:0x9253d0, 228 B x2)
// src: RTTI CSchemaAttributeType_String, CSchemaAttributeType_DynamicRecipeComponent;
//      real generated econ_gcmessages.pb.cc.
// Recipe: --ltcg --toolset 14.29.30148 --profile valve
//         --flags "/Iwork/include /Ob3 /fp:fast /d2OptimizeMagicStatics-"
//         --protobuf-obj econ_gcmessages@CAttribute_String+CAttribute_ItemDynamicRecipeComponent
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <string>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "econ_gcmessages.pb.h"

void operator delete(void* p, size_t n) noexcept;

// volatile: interlocked counter passed to _InterlockedIncrement (takes volatile long*)
extern volatile long g_nStringAttrLiveAllocs;
extern int64_t g_nStringAttrTotalAllocs;
// volatile: interlocked counter passed to _InterlockedIncrement (takes volatile long*)
extern volatile long g_nRecipeAttrLiveAllocs;
extern int64_t g_nRecipeAttrTotalAllocs;

namespace google { namespace protobuf {
class TextFormat {
public:
    static bool ParseFromString(const std::string& input, Message* output);
};
}} // namespace google::protobuf

void CSchemaAttributeType_AppendStringHelper(void* pOut, const void* pKey, const CAttribute_String* pVal);
void CSchemaAttributeType_AppendRecipeHelper(void* pOut, const void* pKey, const CAttribute_ItemDynamicRecipeComponent* pVal);

struct CEconItemAttributeDefinition;

class CSchemaAttributeType_String {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void ConvertValue(const void* pSrc, CAttribute_String* pValue); // slot 12 (+0x60)

    virtual void InitializeNewEconAttributeValue(CAttribute_String** ppOut) const;
    virtual void AppendAttribute(void* pOut, const void* pKey, const void* pSrc);
};

void CSchemaAttributeType_String::InitializeNewEconAttributeValue(CAttribute_String** ppOut) const
{
    *ppOut = new CAttribute_String();
    _InterlockedIncrement(&g_nStringAttrLiveAllocs);
    ++g_nStringAttrTotalAllocs;
}

void CSchemaAttributeType_String::AppendAttribute(void* pOut, const void* pKey, const void* pSrc)
{
    CAttribute_String tmp;
    ConvertValue(pSrc, &tmp);
    CSchemaAttributeType_AppendStringHelper(pOut, pKey, &tmp);
}

class CSchemaAttributeType_DynamicRecipeComponent {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void ConvertValue(const void* pSrc, CAttribute_ItemDynamicRecipeComponent* pValue); // slot 12 (+0x60)

    virtual void InitializeNewEconAttributeValue(CAttribute_ItemDynamicRecipeComponent** ppOut) const;
    virtual bool BConvertStringToEconAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const char* pszIn, CAttribute_ItemDynamicRecipeComponent** ppOut, bool bFallback) const;
    virtual void AppendAttribute(void* pOut, const void* pKey, const void* pSrc);
};

void CSchemaAttributeType_DynamicRecipeComponent::InitializeNewEconAttributeValue(CAttribute_ItemDynamicRecipeComponent** ppOut) const
{
    *ppOut = new CAttribute_ItemDynamicRecipeComponent();
    _InterlockedIncrement(&g_nRecipeAttrLiveAllocs);
    ++g_nRecipeAttrTotalAllocs;
}

bool CSchemaAttributeType_DynamicRecipeComponent::BConvertStringToEconAttributeValue(
    const CEconItemAttributeDefinition* pAttrDef, const char* pszIn, CAttribute_ItemDynamicRecipeComponent** ppOut, bool bFallback) const
{
    (void)pAttrDef;
    (void)bFallback;
    std::string str(pszIn);
    CAttribute_ItemDynamicRecipeComponent tmp;
    if (!google::protobuf::TextFormat::ParseFromString(str, &tmp))
        return false;
    (*ppOut)->CopyFrom(tmp);
    return true;
}

void CSchemaAttributeType_DynamicRecipeComponent::AppendAttribute(void* pOut, const void* pKey, const void* pSrc)
{
    CAttribute_ItemDynamicRecipeComponent tmp;
    ConvertValue(pSrc, &tmp);
    CSchemaAttributeType_AppendRecipeHelper(pOut, pKey, &tmp);
}
