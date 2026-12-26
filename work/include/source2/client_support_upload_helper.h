#pragma once
// src: RTTI (.?AVCSupportUploadHelper@@ in client.dll:0x20b2d0)
// Canonical Source 2 CSupportUploadHelper header (reads client_friend_request_handler.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_friend_request_handler.h"

class CSupportUploadHelper {
public:
    virtual ~CSupportUploadHelper(); // src: client.dll:0x20b2d0
};
static_assert(sizeof(CSupportUploadHelper) == 0x08, "CSupportUploadHelper size");
