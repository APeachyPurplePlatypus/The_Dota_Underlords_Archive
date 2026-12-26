// src: RTTI server.dll 0x9dcb40 CSchemaUtlVectorManipulator slot 2.
#include "source2/econ_item_attribute.h"
#include "source2/network_utlvector.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

using AttributeVector = CUtlVector<CEconItemAttribute, CNetworkUtlVector_MemoryType<CEconItemAttribute, -1>>;
template void CSchemaUtlVectorManipulator<AttributeVector, CEconItemAttribute>::Swap(void*, int, int);
