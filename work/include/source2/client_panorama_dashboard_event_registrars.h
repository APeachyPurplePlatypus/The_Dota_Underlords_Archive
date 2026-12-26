#pragma once
// src: str ("DACShowPostGame" @ 0x8ad2, "DACShowPlayPage_SelectGameMode" @ 0x86f2,
//           "DACShowPlayPage" @ 0x8672, "DACShowPatchNotesPage" @ 0x8572,
//           "DACShowMapPropEditor" @ 0x82b2, "DACShowLoadoutPage" @ 0x7e42,
//           "DACShowHomePage" @ 0x7802)
//      client.dll:0x0e8990..0x0e8b70 (7)
// Canonical Panorama UI dashboard page-navigation event handler registrars
// (reads client_panorama_event_registrars.h & panorama_event.h read-only).

#include "client_panorama_event_registrars.h"

extern CUIEventType g_EventType_DACShowPostGame;                // src: client.dll:0x10a87cc
extern CUIEventType g_EventType_DACShowPlayPage_SelectGameMode; // src: client.dll:0x10a8754
extern CUIEventType g_EventType_DACShowPlayPage;                // src: client.dll:0x10a8750
extern CUIEventType g_EventType_DACShowPatchNotesPage;          // src: client.dll:0x10a8748
extern CUIEventType g_EventType_DACShowMapPropEditor;           // src: client.dll:0x10a8734
extern CUIEventType g_EventType_DACShowLoadoutPage;             // src: client.dll:0x10a8710
extern CUIEventType g_EventType_DACShowHomePage;                // src: client.dll:0x10a86d4

extern void OnEvent_DACShowPostGame();                // src: client.dll:0x0eabe0
extern void OnEvent_DACShowPlayPage_SelectGameMode(); // src: client.dll:0x0eada0
extern void OnEvent_DACShowPlayPage();                // src: client.dll:0x0eae20
extern void OnEvent_DACShowPatchNotesPage();          // src: client.dll:0x0eae60
extern void OnEvent_DACShowMapPropEditor();           // src: client.dll:0x0eb020
extern void OnEvent_DACShowLoadoutPage();             // src: client.dll:0x0eb270
extern void OnEvent_DACShowHomePage();                // src: client.dll:0x0eb430

void RegisterHandler_DACShowPostGame(void* pObj);                // src: client.dll:0x0e8990
void RegisterHandler_DACShowPlayPage_SelectGameMode(void* pObj); // src: client.dll:0x0e89e0
void RegisterHandler_DACShowPlayPage(void* pObj);                // src: client.dll:0x0e8a30
void RegisterHandler_DACShowPatchNotesPage(void* pObj);          // src: client.dll:0x0e8a80
void RegisterHandler_DACShowMapPropEditor(void* pObj);           // src: client.dll:0x0e8ad0
void RegisterHandler_DACShowLoadoutPage(void* pObj);             // src: client.dll:0x0e8b20
void RegisterHandler_DACShowHomePage(void* pObj);                // src: client.dll:0x0e8b70
