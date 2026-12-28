#pragma once
// src: str "ScriptVmStringFromVariant failed to unpack parameter variant type %d\n", "ScriptVmKeyValueFromVariant failed to unpack
//      parameter variant type %d\n", "ScriptVmKeyValueToVariant failed to package parameter %s (type %d)\n" (server.dll:0x3e8d90..0x3e9950)
// Conversion between the values and tables of the script VM and KeyValues. The names of the two table functions are guesses.
#include "variant.h"

class IScriptVM;
class KeyValues;

const int SCRIPT_VALUE_TEXT_SIZE = 128; // src: every V_snprintf of server.dll:0x3e8d90 and 0x3e8f90 passes 0x80. guess: name

// A number of 64 bits becomes text in pszBuf (SCRIPT_VALUE_TEXT_SIZE bytes); the value then points into that buffer.
bool ScriptVmKeyValueToVariant(IScriptVM* pVM, KeyValues* pKV, CVariant& value, char* pszBuf); // server.dll:0x3e8d90
bool ScriptVmStringFromVariant(const CVariant& value, char* pszBuf);                           // server.dll:0x3e8f90
KeyValues* ScriptVmKeyValueFromVariant(IScriptVM* pVM, const CVariant& value);                 // server.dll:0x3e91c0
// The second parameter is passed as "" and never read. guess: its meaning
KeyValues* ScriptVmKeyValuesFromTable(IScriptVM* pVM, const char* pszName, HSCRIPT hTable); // server.dll:0x3e9590
// The third parameter is passed as null and never read. guess: its meaning
HSCRIPT ScriptVmTableFromKeyValues(IScriptVM* pVM, KeyValues* pKV, HSCRIPT hUnused); // server.dll:0x3e9820
