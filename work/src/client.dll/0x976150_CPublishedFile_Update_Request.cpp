// src: RTTI CPublishedFile_Update_Request, deleting destructor in vtable slot 0.
// The generated SharedDtor handles the four singular strings before tags_ is destroyed.
#include "publishedfile_update_request.pb.h"

CPublishedFile_Update_Request::~CPublishedFile_Update_Request() {
    SharedDtor();
}
