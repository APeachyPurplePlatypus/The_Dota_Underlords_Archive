// src: public SDK gcsdk/protobufsharedobject.cpp (names and signatures); vtable slots 2, 3 and 5 of every
//      CProtoBufSharedObject<> (e.g. client.dll:0xe444b8). Area gcsdk.
#include "source2/gcsdk_pbso_p18.h"
#include "source2/tier1/utlbuffer.h"

namespace GCSDK {

// client.dll:0xa9afa0, server.dll:0xb3f900
bool CProtoBufSharedObjectBase::BParseFromMessage(CSOID owner, CUtlBuffer& buf) {
    return GetPObject()->ParseFromArray(buf.Base(), buf.TellMaxPut());
}

// client.dll:0xa9afd0, server.dll:0xb3f930
bool CProtoBufSharedObjectBase::BUpdateFromNetwork(const CSharedObject& objUpdate) {
    google::protobuf::Message* pMessage = GetPObject();
    const google::protobuf::Message* pOther = static_cast<const CProtoBufSharedObjectBase&>(objUpdate).GetPObject();
    pMessage->CopyFrom(*pOther);
    return true;
}

// client.dll:0xa9b010, server.dll:0xb3f970
void CProtoBufSharedObjectBase::Copy(const CSharedObject& soRHS) {
    google::protobuf::Message* pMessage = GetPObject();
    const google::protobuf::Message* pOther = static_cast<const CProtoBufSharedObjectBase&>(soRHS).GetPObject();
    pMessage->CopyFrom(*pOther);
}

} // namespace GCSDK
