// src: schema - gcsdk_gcmessages.proto, CMsgGCToClientPollConvarResponse field 2.
// CGCToClientPollConvarJob passes the console variable's C string to this overload.
#include "gcsdk_gcmessages.pb.h"

extern void (CMsgGCToClientPollConvarResponse::* const kSetConvarValue)(const char*) =
    &CMsgGCToClientPollConvarResponse::set_convar_value;
