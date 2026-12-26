// src: RTTI - CCloud_UserFile, generalized CopyFrom and MergeFrom (protoc 3.5.1).
#include "source2/cloud_user_file.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

void CCloud_UserFile::MergeFrom(const pb::Message& from) {
    const auto* source = pb::internal::DynamicCastToGenerated<const CCloud_UserFile>(&from);
    if (!source)
        pb::internal::ReflectionOps::Merge(from, this);
    else
        MergeFrom(*source);
}

void CCloud_UserFile::CopyFrom(const pb::Message& from) {
    if (&from == this)
        return;
    Clear();
    MergeFrom(from);
}
