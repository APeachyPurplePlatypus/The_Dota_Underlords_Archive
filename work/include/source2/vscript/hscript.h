#pragma once
// src: public SDK vscript/ivscript.h (DECLARE_POINTER_HANDLE(HSCRIPT)); builders store FIELD_HSCRIPT (0x1f) for it.
// Minimal declarations for class headers that only declare script-bound methods; the class-description
// structures and macros are in vscript/ivscript.h.
typedef struct HSCRIPT__* HSCRIPT;
struct CScriptVariant;                  // script variant value (declared in vscript_binding_g15.h)
typedef CScriptVariant ScriptVariant_t; // SDK name
