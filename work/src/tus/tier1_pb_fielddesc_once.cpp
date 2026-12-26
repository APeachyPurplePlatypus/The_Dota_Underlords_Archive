// src: host.dll:0x1b04f0 (3ch), 0x1b0560 (3ch); server.dll:0x6d5650 (3ch), 0x6d56c0 (3ch);
//      client.dll:0x5b7750 (3ch), 0x5b77c0 (3ch) (3-DLL shared google::protobuf::FieldDescriptor::{type, is_map})
// Reconstructed Source 2 Translation Unit: COMDAT instantiations of upstream protobuf 3.5.1
// FieldDescriptor::type() and FieldDescriptor::is_map() directly from real vendor google/protobuf/descriptor.h.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/vendor/protobuf-3.5.1/src`).

#include "source2/tier0_memalloc.h"
#include "google/protobuf/descriptor.h"

extern google::protobuf::FieldDescriptor::Type (google::protobuf::FieldDescriptor::*const g_pFieldDescriptorType)() const =
    &google::protobuf::FieldDescriptor::type;
extern bool (google::protobuf::FieldDescriptor::*const g_pFieldDescriptorIsMap)() const =
    &google::protobuf::FieldDescriptor::is_map;
