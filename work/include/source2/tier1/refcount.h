#pragma once
// src: public/tier1/refcount.h (Source SDK 2013) SafeRelease helper.
// Expanded in client.dll:0xb7bb1b (~CHTML), 0xb847cc (CHTML::OpenURL), 0xb84d5c (CHTML::OpenURLWithPostData).

template <typename T>
inline void SafeRelease(T*& pObj) {
    if (pObj) {
        pObj->Release();
        pObj = nullptr;
    }
}
