#pragma once
// Argument types of panorama events that have no shared definition yet. The argument list builders of panorama_event_arglist.h
// read only their names. src: the RTTI type descriptors that the builders pass to type_info::name (addresses: client.dll).
// guess: every member name, and int as the underlying type of the enumerations.
#include <stdint.h>
#include "client_notification_subtype.h" // SNotificationSubtype, 0x1352d0

class CDACItemDefinition;
class CUI_Page;
class C_DACMapProp;
class CMsgCombatMetersSnapshot;
class CMsgIndividualPostMatchStats;
class CMsgPublicPostMatchStats;
class CMsgRoundCombat;
struct EconItemIDs_t; // 0x1001f0

enum EDACChartType : int;            // 0x20fc80
enum EDACGameMode : int;             // 0xc56b0
enum EDACLastGameLaunchOrigin : int; // 0x147ef0
enum EDACMatchMode : int;            // 0x146250
enum EDACResponseConcept : int;      // 0x6ca430
enum EResult : int;                  // 0x1cf860; public SDK steamclientpublic.h
enum EUnitKeyword : int;             // 0x1b8e00
enum GenericPopupResult_t : int;     // 0x93fba0
enum UnitStatusLabel : int32_t;      // 0x231d20

class CDACUIFindOpponentState {
public:
    enum EFindingState : int; // 0xef070
};

class DACPuzzleID_t { // 0x147ef0
public:
    uint32_t m_nValue;
};

class EventChallengeID_t { // 0x9f680
public:
    uint16_t m_nValue;
};

class itemid_t { // 0x100440
public:
    uint64_t m_nValue;
};

struct MatchStateTransition { // 0x132b50
    uint64_t m_nFromState;
    uint64_t m_nToState;
    uint64_t m_nReason;
};
