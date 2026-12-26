// The registrations of the network field serializers, the same 17 functions in client.dll and server.dll. The registered name is the string of each function; the names of the
// callbacks are guesses after it and after what their bodies do. A callback that several serializers share is one function in both modules.
#include "source2/network_field_serializer.h"

const void* NoNetFieldFunction(); // src: client.dll:0x742a0, server.dll:0x95270

bool IsNetFieldAlwaysSent(); // src: client.dll:0x74430, server.dll:0x951f0

bool FormatNetFieldNotSupported(const void* pValue, NetFieldTextOutput_t* pOutput); // src: client.dll:0x74440, server.dll:0x95290
bool FormatGameSceneNodeHandle(const void* pValue, NetFieldTextOutput_t* pOutput); // src: client.dll:0x713ca0, server.dll:0x756080
bool FormatEntityHandle(const void* pValue, NetFieldTextOutput_t* pOutput); // src: client.dll:0xa55060, server.dll:0xb27570

int GetSimulationTime(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x262410, server.dll:0x3ad6f0
int GetFuncRotatingSimulationTime(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x2625e0, server.dll:0x3ad8c0
int GetStepSimulationFuncRotatingAngles(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x262780, server.dll:0x3ada60
int GetCroppedPlayerFlags(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x2628d0, server.dll:0x3adbd0
int GetClampedHealth(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x2629b0, server.dll:0x3adcb0
int GetMinusOne(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x262a80, server.dll:0x3add80
int GetAngleNormalizedPositive(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x262b70, server.dll:0x3ade70
int GetGameSceneNodeHandle(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x713c00, server.dll:0x755f90
int GetStepSimulationOrigin(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x713f60, server.dll:0x756350
int GetStepSimulationAngles(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x714080, server.dll:0x7565b0
int GetOriginCellX(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x71c310, server.dll:0x769890
int GetOriginCellY(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x71c220, server.dll:0x7695f0
int GetOriginCellZ(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x71c120, server.dll:0x769340
int GetOriginPosX(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x71bd20, server.dll:0x768d80
int GetOriginPosY(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x71bc40, server.dll:0x768ae0
int GetOriginPosZ(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0x71bb60, server.dll:0x768840
int GetEntityHandle(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue); // src: client.dll:0xa5b1f0, server.dll:0xb2d970

int SetRawSimulationTime(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x262450, server.dll:0x3ad730
int SetRawStepSimulationFuncRotatingAngles(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x262810, server.dll:0x3adb10
int SetRawCroppedPlayerFlags(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x262900, server.dll:0x3adc00
int SetRawMinusOne(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x262ab0, server.dll:0x3addb0
int SetRawGameSceneNodeHandle(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x713c50, server.dll:0x755fe0
int SetRawStepSimulationOrigin(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x713fc0, server.dll:0x7564f0
int SetRawOriginCellX(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x71c250, server.dll:0x7697d0
int SetRawOriginCellY(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x71c150, server.dll:0x769520
int SetRawOriginCellZ(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x71c060, server.dll:0x769280
int SetRawOriginPosX(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x71bcc0, server.dll:0x768d20
int SetRawOriginPosY(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x71bbe0, server.dll:0x768a80
int SetRawOriginPosZ(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0x71bb00, server.dll:0x7687e0
int SetRawEntityHandle(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue); // src: client.dll:0xa5d860, server.dll:0xb2ff50

int SetSimulationTime(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x27f2a0, server.dll:0x3c0d70
int SetStepSimulationFuncRotatingAngles(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x27f270, server.dll:0x3c0d40
int SetCroppedPlayerFlags(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x27f250, server.dll:0x3c0d20
int SetClampedHealth(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x27f230, server.dll:0x3c0d00
int SetMinusOne(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x27f200, server.dll:0x3c0cd0
int SetAngleNormalizedPositive(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x27f1e0, server.dll:0x3c0cb0
int SetGameSceneNodeHandle(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71c370, server.dll:0x769aa0
int SetStepSimulationOrigin(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71c340, server.dll:0x769a70
int SetOriginCellX(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71bf80, server.dll:0x7691a0
int SetOriginCellY(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71be90, server.dll:0x7690b0
int SetOriginCellZ(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71bda0, server.dll:0x768fc0
int SetOriginPosX(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71baa0, server.dll:0x768780
int SetOriginPosY(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71ba40, server.dll:0x768720
int SetOriginPosZ(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0x71b9e0, server.dll:0x7686c0
int SetEntityHandle(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue); // src: client.dll:0xa5ddb0, server.dll:0xb304a0

const char* GetName_simulationTimeSerializer(); // src: client.dll:0x262540, server.dll:0x3ad820
const char* GetName_funcRotatingSimulationTimeSerializer(); // src: client.dll:0x262640, server.dll:0x3ad920
const char* GetName_StepSimulationFuncRotatingAnglesSerializer(); // src: client.dll:0x262830, server.dll:0x3adb30
const char* GetName_CropFlagsToPlayerFlagBitsLength(); // src: client.dll:0x262910, server.dll:0x3adc10
const char* GetName_ClampHealth(); // src: client.dll:0x2629e0, server.dll:0x3adce0
const char* GetName_minusone(); // src: client.dll:0x262ad0, server.dll:0x3addd0
const char* GetName_angle_normalize_positive(); // src: client.dll:0x262bb0, server.dll:0x3adeb0
const char* GetName_gameSceneNode(); // src: client.dll:0x713ec0, server.dll:0x7562b0
const char* GetName_gameSceneNodeStepSimulationOriginSerializer(); // src: client.dll:0x713fe0, server.dll:0x756510
const char* GetName_gameSceneNodeStepSimulationAnglesSerializer(); // src: client.dll:0x7140e0, server.dll:0x756650
const char* GetName_cellx(); // src: client.dll:0x714180, server.dll:0x7566f0
const char* GetName_celly(); // src: client.dll:0x714190, server.dll:0x756700
const char* GetName_cellz(); // src: client.dll:0x7141a0, server.dll:0x756710
const char* GetName_posx(); // src: client.dll:0x714360, server.dll:0x7568d0
const char* GetName_posy(); // src: client.dll:0x714370, server.dll:0x7568e0
const char* GetName_posz(); // src: client.dll:0x714380, server.dll:0x7568f0
const char* GetName_ehandle(); // src: client.dll:0xa551f0, server.dll:0xb27710

// src: client.dll:0x262550, server.dll:0x3ad830
void RegisterNetFieldSerializer_simulationTimeSerializer(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("simulationTimeSerializer", nFlags, 2, 1, GetSimulationTime, SetRawSimulationTime, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_simulationTimeSerializer, GetSimulationTime, SetSimulationTime);
}

// src: client.dll:0x262650, server.dll:0x3ad930
void RegisterNetFieldSerializer_funcRotatingSimulationTimeSerializer(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("funcRotatingSimulationTimeSerializer", nFlags, 2, 1, GetFuncRotatingSimulationTime, SetRawSimulationTime, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_funcRotatingSimulationTimeSerializer, GetFuncRotatingSimulationTime, SetSimulationTime);
}

// src: client.dll:0x262840, server.dll:0x3adb40
void RegisterNetFieldSerializer_StepSimulationFuncRotatingAnglesSerializer(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("StepSimulationFuncRotatingAnglesSerializer", nFlags, 3, 3, GetStepSimulationFuncRotatingAngles, SetRawStepSimulationFuncRotatingAngles, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_StepSimulationFuncRotatingAnglesSerializer, GetStepSimulationFuncRotatingAngles, SetStepSimulationFuncRotatingAngles);
}

// src: client.dll:0x262920, server.dll:0x3adc20
void RegisterNetFieldSerializer_CropFlagsToPlayerFlagBitsLength(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("CropFlagsToPlayerFlagBitsLength", nFlags, 2, 1, GetCroppedPlayerFlags, SetRawCroppedPlayerFlags, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_CropFlagsToPlayerFlagBitsLength, GetCroppedPlayerFlags, SetCroppedPlayerFlags);
}

// src: client.dll:0x2629f0, server.dll:0x3adcf0
void RegisterNetFieldSerializer_ClampHealth(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("ClampHealth", nFlags, 1, 1, GetClampedHealth, SetRawCroppedPlayerFlags, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_ClampHealth, GetClampedHealth, SetClampedHealth);
}

// src: client.dll:0x262ae0, server.dll:0x3adde0
void RegisterNetFieldSerializer_minusone(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("minusone", nFlags, 2, 1, GetMinusOne, SetRawMinusOne, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_minusone, GetMinusOne, SetMinusOne);
}

// src: client.dll:0x262bc0, server.dll:0x3adec0
void RegisterNetFieldSerializer_angle_normalize_positive(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("angle_normalize_positive", nFlags, 3, 1, GetAngleNormalizedPositive, SetRawCroppedPlayerFlags, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_angle_normalize_positive, GetAngleNormalizedPositive, SetAngleNormalizedPositive);
}

// src: client.dll:0x713ed0, server.dll:0x7562c0
void RegisterNetFieldSerializer_gameSceneNode(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("gameSceneNode", nFlags, 2, 1, GetGameSceneNodeHandle, SetRawGameSceneNodeHandle, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatGameSceneNodeHandle, GetName_gameSceneNode, GetGameSceneNodeHandle, SetGameSceneNodeHandle);
}

// src: client.dll:0x713ff0, server.dll:0x756520
void RegisterNetFieldSerializer_gameSceneNodeStepSimulationOriginSerializer(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("gameSceneNodeStepSimulationOriginSerializer", nFlags, 3, 3, GetStepSimulationOrigin, SetRawStepSimulationOrigin, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_gameSceneNodeStepSimulationOriginSerializer, GetStepSimulationOrigin, SetStepSimulationOrigin);
}

// src: client.dll:0x7140f0, server.dll:0x756660
void RegisterNetFieldSerializer_gameSceneNodeStepSimulationAnglesSerializer(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("gameSceneNodeStepSimulationAnglesSerializer", nFlags, 3, 3, GetStepSimulationAngles, SetRawStepSimulationFuncRotatingAngles, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_gameSceneNodeStepSimulationAnglesSerializer, GetStepSimulationAngles, SetStepSimulationFuncRotatingAngles);
}

// src: client.dll:0x7141b0, server.dll:0x756720
void RegisterNetFieldSerializer_cellx(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("cellx", nFlags, 1, 1, GetOriginCellX, SetRawOriginCellX, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_cellx, GetOriginCellX, SetOriginCellX);
}

// src: client.dll:0x714240, server.dll:0x7567b0
void RegisterNetFieldSerializer_celly(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("celly", nFlags, 1, 1, GetOriginCellY, SetRawOriginCellY, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_celly, GetOriginCellY, SetOriginCellY);
}

// src: client.dll:0x7142d0, server.dll:0x756840
void RegisterNetFieldSerializer_cellz(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("cellz", nFlags, 1, 1, GetOriginCellZ, SetRawOriginCellZ, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_cellz, GetOriginCellZ, SetOriginCellZ);
}

// src: client.dll:0x714390, server.dll:0x756900
void RegisterNetFieldSerializer_posx(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("posx", nFlags, 3, 1, GetOriginPosX, SetRawOriginPosX, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_posx, GetOriginPosX, SetOriginPosX);
}

// src: client.dll:0x714420, server.dll:0x756990
void RegisterNetFieldSerializer_posy(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("posy", nFlags, 3, 1, GetOriginPosY, SetRawOriginPosY, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_posy, GetOriginPosY, SetOriginPosY);
}

// src: client.dll:0x7144b0, server.dll:0x756a20
void RegisterNetFieldSerializer_posz(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("posz", nFlags, 3, 1, GetOriginPosZ, SetRawOriginPosZ, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatNetFieldNotSupported, GetName_posz, GetOriginPosZ, SetOriginPosZ);
}

// src: client.dll:0xa56300, server.dll:0xb28820
void RegisterNetFieldSerializer_ehandle(uint32_t nFlags) {
    g_pNetworkSerializerRegistry->RegisterFieldSerializer("ehandle", nFlags, 2, 1, GetEntityHandle, SetRawEntityHandle, NoNetFieldFunction, IsNetFieldAlwaysSent,
        FormatEntityHandle, GetName_ehandle, GetEntityHandle, SetEntityHandle);
}
