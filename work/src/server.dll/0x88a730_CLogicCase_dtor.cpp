// src: RTTI .?AVCLogicCase@@ (vtable slot 1); schema CLogicCase (17 outputs). The destructor is the implicit one: each
//      output releases its variant value, last member first.
#include "include/w176_logic_case.h"

// server.dll:0x88a730 (217 B), scalar deleting destructor; the constructor is defined here to emit the vtable.
CLogicCase::CLogicCase() = default;
