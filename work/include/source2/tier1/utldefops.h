#pragma once
// src: public SDK tier1/utlrbtree.h (CDefOps, DefLessFunc): the less functions that a map takes as a plain pointer.
template <typename T>
class CDefOps {
public:
    static bool LessFunc(const T& lhs, const T& rhs) { return lhs < rhs; } // uint32: server.dll:0x1f0270, client.dll:0x86d10
};
#define DefLessFunc(type) CDefOps<type>::LessFunc
