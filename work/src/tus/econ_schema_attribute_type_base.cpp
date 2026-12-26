// rf1 2026-11-29: ISchemaAttributeTypeBase<T>::GetTypeUniqueIdentifier (vtable slot 1), 7 instantiations, server.dll
// 0x9c8ca0..0x9c94d0 and client.dll 0x91eb60..0x91f390 (104 B each). Replaces
// work/src/server.dll/0x9c8ca0_CSchemaAttributeType_Vector_ClassId.cpp, which recorded all 14 addresses under one free
// function with one static (ra1 reference-target audit).
// src: public Source SDK 2013 game/shared/econ/econ_item.h (GetAttributeTypeUniqueIdentifier<T>, ISchemaAttributeTypeBase);
//      RTTI .?AV?$ISchemaAttributeTypeBase@VVector@@@@ etc. at each vtable (work/cal/rf1/gen/gen_typeid.py).
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast
#include "../../include/source2/econ_schema_attribute_type_base.h"

class Vector;
class CAttribute_Socket;
class CAttribute_ItemDynamicRecipeComponent;
class CAttribute_String;

template unsigned int ISchemaAttributeTypeBase<Vector>::GetTypeUniqueIdentifier() const;
template unsigned int ISchemaAttributeTypeBase<CAttribute_Socket>::GetTypeUniqueIdentifier() const;
template unsigned int ISchemaAttributeTypeBase<float>::GetTypeUniqueIdentifier() const;
template unsigned int ISchemaAttributeTypeBase<uint64_t>::GetTypeUniqueIdentifier() const;
template unsigned int ISchemaAttributeTypeBase<uint32_t>::GetTypeUniqueIdentifier() const;
template unsigned int ISchemaAttributeTypeBase<CAttribute_ItemDynamicRecipeComponent>::GetTypeUniqueIdentifier() const;
template unsigned int ISchemaAttributeTypeBase<CAttribute_String>::GetTypeUniqueIdentifier() const;
