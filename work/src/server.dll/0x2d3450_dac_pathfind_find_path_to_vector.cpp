// Console command "dac_pathfind_find_path_to_vector".
// src: str of the name (registration server.dll:0x038840 gives the function below as its callback); help text "DAC: Finds a path between two vectors"
#include <stdlib.h>
#include "source2/client_command_args.h"
#include "source2/dac_unit_runtime.h"

bool FindPathBetweenPositions(CDAC_Pathfinder* pPathfinder, DACUnitPath_t* pPath, Vector vecFrom, Vector vecTarget); // src: server.dll:0x2cdd00 guess: name
void DrawUnitPath(DACUnitPath_t* pPath); // src: server.dll:0x2d2bc0 guess: name

// server.dll:0x2d3450 (334 B): dac_pathfind_find_path_to_vector <from x> <from y> <target x> <target y>
void CC_DAC_FindPathToVector(const CCommandContext& context, const CCommand& args)
{
    if (args.ArgC() < 5)
        return;

    DACUnitPath_t path(nullptr);
    Vector vecFrom;
    vecFrom.x = atof(args[1]);
    vecFrom.y = atof(args[2]);
    Vector vecTarget;
    vecTarget.x = atof(args[3]);
    vecTarget.y = atof(args[4]);
    if (FindPathBetweenPositions(&g_DACPathfinder, &path, vecFrom, vecTarget))
        DrawUnitPath(&path);
}
