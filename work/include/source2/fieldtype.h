#pragma once
// src: public Source 2 SDK public/datamap.h (`fieldtype_t`); values as stored by the script-description builders and
//      tested by the entity input handlers of this build (0x1d default return type, 0x1e const char*, 0x1f HSCRIPT,
//      0x20 variant, 0x22 double, 0x26 string token). Moved here unchanged from vscript/ivscript.h so that the vscript
//      header and the entity I/O headers (variant.h, entity_io.h) share ONE declaration and can be seen together.
#include <stdint.h>

enum fieldtype_t : uint8_t {
    FIELD_VOID = 0,
    FIELD_FLOAT32 = 1,
    FIELD_STRING = 2,
    FIELD_VECTOR = 3,
    FIELD_QUATERNION = 4,
    FIELD_INT32 = 5,
    FIELD_BOOLEAN = 6,
    FIELD_INT16 = 7,
    FIELD_CHARACTER = 8,
    FIELD_EHANDLE = 13,      // src: client 0x6dc680 EntityText / EntityBounds first parameter
    FIELD_VECTOR2D = 25,     // src: client 0x6dc680 Line2D / FilledRect2D parameters
    FIELD_VECTOR4D = 27,     // src: server.dll:0xa35d0, four floats; public Source 2 SDK datamap.h
    FIELD_TYPEUNKNOWN = 29,
    FIELD_CSTRING = 30,
    FIELD_HSCRIPT = 31,
    FIELD_VARIANT = 32,
    FIELD_UINT64 = 33,
    FIELD_FLOAT64 = 34,
    FIELD_UINT32 = 37,
    FIELD_UTLSTRINGTOKEN = 38,
    FIELD_QANGLE = 39,
};
