// src: str "CSoundOpvarSetEntity" input table ("InputChangeOpvarValue", "InputChangeOpvarValueAndSet";
//      server.dll:0x94c6f0).
#include "source2/server_entity_input_ops.h"
#include "source2/entity_io.h"

// server.dll:0x94d110 (179 B)
void CSoundOpvarSetEntityOps::InputChangeOpvarValue(inputdata_t& inputdata) {
    if (m_nOpvarType == 0) {
        m_flOpvarValue = InputValueFloat(inputdata.value);
    } else if (m_nOpvarType == 1) {
        CUtlSymbolLarge iszValue = AllocPooledString(InputValueString(inputdata.value));
        m_OpvarValueString = iszValue;
    }
}

// server.dll:0x94d1d0 (197 B)
void CSoundOpvarSetEntityOps::InputChangeOpvarValueAndSet(inputdata_t& inputdata) {
    InputChangeOpvarValue(inputdata);
    SetOpvar();
}
