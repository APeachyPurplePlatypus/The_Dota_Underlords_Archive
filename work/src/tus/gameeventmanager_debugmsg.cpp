// src: RTTI (.?AVCGameEventManager@@, .?AVCGameEvent@@, .?AVIGameEvent@@);
//      str "%s\n{\n", "\t\"%s\" \"%s\" // local\n", "\t\"%s\" \"%s\"\n", "\t\"%s\" \"%.2f\"\n",
//          "\t\"%s\" \"%llu\"\n", "\t\"%s\" \"%i\"\n", "}\n";
//      server.dll:0x74bb50 (488 B, 7ch), client.dll:0x70a1d0 (488 B, 7ch).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include /Iwork/include/source2

#include "source2/gameeventmanager.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlstringbuilder.h"

void CGameEventManager::DebugMsg(IGameEvent* event, CUtlString& out) { // src: server.dll:0x74bb50, client.dll:0x70a1d0 (488 B x2, 7ch x2); guess: name
    CGameEvent* pGameEvent = dynamic_cast<CGameEvent*>(event);
    if (!pGameEvent) {
        return;
    }

    CGameEventDescriptor* pDesc = pGameEvent->m_pDescriptor;
    if (!pDesc) {
        return;
    }

    CUtlStringBuilder str;
    str.Format("%s\n{\n", event->GetName());

    KeyValues* key = pDesc->m_pKeys->GetFirstSubKey();
    while (key) {
        const char* keyName = key->GetName();
        int type = key->GetInt();
        switch (type) {
        case CGameEventDescriptor::TYPE_LOCAL:
            str.AppendFormat("\t\"%s\" \"%s\" // local\n", keyName, event->GetString(keyName));
            break;
        case CGameEventDescriptor::TYPE_STRING:
            str.AppendFormat("\t\"%s\" \"%s\"\n", keyName, event->GetString(keyName));
            break;
        case CGameEventDescriptor::TYPE_FLOAT:
            str.AppendFormat("\t\"%s\" \"%.2f\"\n", keyName, event->GetFloat(keyName));
            break;
        case CGameEventDescriptor::TYPE_UINT64:
            str.AppendFormat("\t\"%s\" \"%llu\"\n", keyName, event->GetUint64(keyName));
            break;
        default:
            str.AppendFormat("\t\"%s\" \"%i\"\n", keyName, event->GetInt(keyName));
            break;
        }
        key = key->GetNextKey();
    }

    str.Append("}\n", 2);
    out = str.String();
}
