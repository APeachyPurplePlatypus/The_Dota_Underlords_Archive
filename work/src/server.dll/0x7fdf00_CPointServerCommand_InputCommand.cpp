// src: str "CPointServerCommand" input table ("InputCommand" / "Command"); public Source SDK game/server/world.cpp /
//      client.cpp CPointServerCommand::InputCommand.
#include "source2/entity_io.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_entities.h"
#include "source2/shared_exact_utils_g16.h"

class CPointServerCommand : public CPointEntity {
public:
    void InputCommand(inputdata_t& inputdata);
};

// server.dll:0x7fdf00 (203 B)
void CPointServerCommand::InputCommand(inputdata_t& inputdata) {
    if (!InputValueString(inputdata.value)[0])
        return;
    engine->ServerCommand(SharedVarArgs("%s\n", InputValueString(inputdata.value)));
}
