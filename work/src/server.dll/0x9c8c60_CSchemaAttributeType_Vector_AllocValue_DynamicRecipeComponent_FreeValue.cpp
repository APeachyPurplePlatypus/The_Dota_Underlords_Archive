// Compiler: MSVC 14.16
// src: RTTI CSchemaAttributeType_Vector / _DynamicRecipeComponent / _String, ISchemaAttributeTypeBase<CAttribute_...> (alloc / free of the attribute's value object, with global counters)
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
class IMemAlloc { public: virtual void* Alloc_Debug(size_t, const char*, int) = 0; virtual void* Alloc(size_t nSize) = 0; };
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
struct Vec3 { float x, y, z; };
class CAttribute_ItemDynamicRecipeComponent { public: virtual ~CAttribute_ItemDynamicRecipeComponent(); };
class CAttribute_String { public: virtual ~CAttribute_String(); };
extern volatile long g_nVectorAllocs;  // volatile: interlocked refcount word, as _InterlockedDecrement takes a volatile long*
extern int64_t g_nVectorAllocTotal;
extern volatile long g_nRecipeValues;  // volatile: interlocked refcount word, as _InterlockedDecrement takes a volatile long*
extern volatile long g_nStringValues;  // volatile: interlocked refcount word, as _InterlockedDecrement takes a volatile long*
class CSchemaAttributeType_Vector { public: virtual void AllocValue(void** ppValue); };
class CSchemaAttributeType_DynamicRecipeComponent { public: virtual void FreeValue(CAttribute_ItemDynamicRecipeComponent** ppValue); };
class CSchemaAttributeType_String { public: virtual void FreeValue(CAttribute_String** ppValue); };
void CSchemaAttributeType_Vector::AllocValue(void** ppValue)
{
    *ppValue = g_pMemAlloc->Alloc(sizeof(Vec3));
    _InterlockedIncrement(&g_nVectorAllocs);
    ++g_nVectorAllocTotal;
}
void CSchemaAttributeType_DynamicRecipeComponent::FreeValue(CAttribute_ItemDynamicRecipeComponent** ppValue)
{
    delete *ppValue;
    _InterlockedDecrement(&g_nRecipeValues);
}
void CSchemaAttributeType_String::FreeValue(CAttribute_String** ppValue)
{
    delete *ppValue;
    _InterlockedDecrement(&g_nStringValues);
}
