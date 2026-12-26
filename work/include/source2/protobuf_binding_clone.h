#pragma once

#include <memory>
#include "source2/protobuf_binding.h"

template <int ID, class T, int G, int R, int U>
google::protobuf::Message* CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::Clone(
    const google::protobuf::Message* pSrc) {
    auto clone = std::make_unique<T>(*static_cast<const T*>(pSrc));
    return clone.release();
}
