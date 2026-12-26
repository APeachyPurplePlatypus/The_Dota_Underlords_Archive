// src: class data description client.dll:0x73d3e0 ("InputSetControlPoint"); str "%d: %f %f %f" (client.dll:0xe5ab28)
#include "../../include/source2/client_particle_system.h"
#include "../../include/source2/entity_io.h"
#include <stdio.h>

// client.dll:0x73ee90 (169 B)
void C_ParticleSystem::InputSetControlPoint(inputdata_t& inputdata) {
    const char* pszValue = InputValueString(inputdata.value);
    if (!pszValue)
        return;
    int nControlPoint = 0;
    Vector vecValue;
    if (sscanf(pszValue, "%d: %f %f %f", &nControlPoint, &vecValue.x, &vecValue.y, &vecValue.z) >= 4)
        SetControlPointValue(nControlPoint, vecValue);
}

