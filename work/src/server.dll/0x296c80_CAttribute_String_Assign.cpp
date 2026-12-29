// src: econ_gcmessages.proto (CAttribute_String::operator=, protobuf 3.5.1 generated inline);
//      callers server.dll:0x296950 (CAttributeIterator_GetTypedAttributeValue<CAttribute_String, CAttribute_String>),
//      server.dll:0x9a3bb0 (CSchemaAttributeType_String);
//      server.dll:0x296c80 / client.dll:0x665c00 (249 B x2, 5 chained unwind chunks).
// Recipe: --ltcg --toolset 14.29.30148 --profile valve
//         --flags "/Ob3 /fp:fast /Iwork/include"
//         --protobuf-obj econ_gcmessages@CAttribute_String
#include "econ_gcmessages.pb.h"

using CAttributeStringAssignFn = CAttribute_String& (CAttribute_String::*)(const CAttribute_String&);
extern const CAttributeStringAssignFn g_pAttributeStringAssign = &CAttribute_String::operator=;
