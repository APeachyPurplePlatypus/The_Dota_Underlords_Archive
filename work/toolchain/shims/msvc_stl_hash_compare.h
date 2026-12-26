// Build shim for cross-compiling protobuf 3.5.1 against the modern MSVC
// STL: std::hash_compare moved to the stdext namespace behind the
// _SILENCE_STDEXT_HASH_DEPRECATION_WARNINGS gate, while protobuf's
// stubs/hash.h still refers to std::hash_compare. Bring the real template
// back into std instead of patching the vendored source. The calibrated
// functions (VersionString, VerifyVersion) never instantiate it.
#pragma once
#ifndef UNDERLORDS_RECON_MSVC_STL_SHIM
#define UNDERLORDS_RECON_MSVC_STL_SHIM
#define _SILENCE_STDEXT_HASH_DEPRECATION_WARNINGS
#include <xhash>
namespace std {
using stdext::hash_compare;
}
#endif
