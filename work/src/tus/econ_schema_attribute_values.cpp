// src: public Source SDK 2013 econ_item_schema.h (ISchemaAttributeTypeBase<T>::LoadByteStreamToEconAttributeValue, vtable slot 6) and
//      econ_item.h (CEconItem::SetDynamicAttributeValue<T>); RTTI .?AV?$ISchemaAttributeTypeBase@...@@ names each T.
#define SOURCE2_NO_GLOBAL_DELETE // the module calls its sized operator delete out of line
#include "source2/econ_item_dynamic_attribute.h"

// client.dll:0x924bd0, 0x928170. The other instances differ: client float (0x9283a0) in the order of two instructions, the server ones
// (0x9cd500, 0x9d1090, 0x9d1300) in the string destructors.
template void CEconItem::SetDynamicAttributeValue<uint32_t>(const CEconItemAttributeDefinition*, const uint32_t&);
template void CEconItem::SetDynamicAttributeValue<uint64_t>(const CEconItemAttributeDefinition*, const uint64_t&);

// server.dll:0x9ce140, 0x9ce1b0, 0x9ce210; client.dll:0x9254e0, 0x925550, 0x9255b0
template void ISchemaAttributeTypeBase<uint32_t>::LoadByteStreamToEconAttributeValue(CEconItem*, const CEconItemAttributeDefinition*, const std::string&) const;
template void ISchemaAttributeTypeBase<uint64_t>::LoadByteStreamToEconAttributeValue(CEconItem*, const CEconItemAttributeDefinition*, const std::string&) const;
template void ISchemaAttributeTypeBase<float>::LoadByteStreamToEconAttributeValue(CEconItem*, const CEconItemAttributeDefinition*, const std::string&) const;
