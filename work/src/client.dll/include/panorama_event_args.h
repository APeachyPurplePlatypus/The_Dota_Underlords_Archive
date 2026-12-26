#pragma once
// Panorama event-argument text parsers shared by the ParseUIEvent* family.
// src: client.dll 0xaf4530 (int arg), 0xaf4bd0 (bool arg); both tokenise with 0xaf55a0.
// The first parameter after the output pointer is the owning IUIContext; the shipped
// helpers do not read it.

namespace panorama {

class IUIContext;

// client.dll:0xaf4530
bool ParseEventArg(int* pOut, IUIContext* pCtx, const char* pszText, const char** ppEnd);
// client.dll:0xaf4bd0
bool ParseEventArg(bool* pOut, IUIContext* pCtx, const char* pszText, const char** ppEnd);

} // namespace panorama

// ---- appended (w106): readers typed on the real panel interface (IUIContext above is the same object seen as IUIPanel, slot 7 = ClientPtr). Needs panorama_panel2d.h included first.
namespace panorama {
class IUIPanel;
// client.dll:0xaf4530
bool ParseEventArg(int* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd);
// client.dll:0xaf4490 (byte-sized integer argument)
bool ParseEventArg(unsigned char* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd);
// client.dll:0xaf47f0 (string argument, heap copy)
bool ParseEventArg(char** ppOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd);
} // namespace panorama
namespace panorama {
// client.dll:0xaf4bd0 (boolean argument, IUIPanel-typed)
bool ParseEventArg(bool* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd);
} // namespace panorama
