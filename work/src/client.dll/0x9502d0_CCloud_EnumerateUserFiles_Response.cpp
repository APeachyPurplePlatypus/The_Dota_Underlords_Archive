// src: RTTI - CCloud_EnumerateUserFiles_Response::Clear.
#include "../../include/source2/cloud_enumerate_user_files_response.h"

void CCloud_EnumerateUserFiles_Response::Clear() {
    files_.Clear();
    total_files_ = 0;
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}
