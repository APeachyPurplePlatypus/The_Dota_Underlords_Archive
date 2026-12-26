// src: str "base_gcmessages.proto" / "gcsdk_gcmessages.proto" / "dac_gcmessages_common.proto" / "dac_gamemessages.proto"
// Protobuf generated AddDescriptorsImpl functions (host.dll: 0x00b760, 0x1114b0, 0x0ada00, 0x043d50)
// Uses upstream protobuf-3.5.1 google/protobuf/stubs/once.h (GoogleOnceInit).
#include <google/protobuf/stubs/once.h>

extern "C" {
    void __cdecl InternalAddGeneratedFile_232920(const void* data, int size);
    void __cdecl InternalRegisterGeneratedFile_1f3470(const char* filename, void (__cdecl *assign_descriptors)());

    void __cdecl InitDefaults_base_gcmessages_0041b0();
    void __cdecl AssignDescriptors_base_gcmessages_00b740();
    extern const char g_rawDesc_base_gcmessages_2f6b40[];

    void __cdecl InitDefaults_gcsdk_gcmessages_10a4b0();
    void __cdecl AssignDescriptors_gcsdk_gcmessages_111490();
    extern const char g_rawDesc_gcsdk_gcmessages_3255d0[];

    void __cdecl InitDefaults_dac_gcmessages_common_0aa920();
    void __cdecl AssignDescriptors_dac_gcmessages_common_0ad9e0();
    extern const char g_rawDesc_dac_gcmessages_common_30cb80[];

    void __cdecl InitDefaults_dac_gamemessages_034900();
    void __cdecl AssignDescriptors_dac_gamemessages_043d30();
    extern const char g_rawDesc_dac_gamemessages_3014f0[];

    void __cdecl AddDescriptors_dep_153250();
    void __cdecl AddDescriptors_dep_0cf4e0();
    void __cdecl AddDescriptors_dep_18f080();

    extern ::google::protobuf::ProtobufOnceType g_once_steammessages_3b6f50;
    extern ::google::protobuf::ProtobufOnceType g_once_dep_3b6998;
    extern ::google::protobuf::ProtobufOnceType g_once_dac_gcmessages_common_3b6720;
    extern ::google::protobuf::ProtobufOnceType g_once_dep_3b72c8;
}

// src: str "base_gcmessages.proto" (host.dll:0x00b760, 119 B)
void __cdecl AddDescriptors_base_gcmessages_Impl() {
    InitDefaults_base_gcmessages_0041b0();
    InternalAddGeneratedFile_232920(g_rawDesc_base_gcmessages_2f6b40, 0x2609);
    InternalRegisterGeneratedFile_1f3470("base_gcmessages.proto", &AssignDescriptors_base_gcmessages_00b740);
    ::google::protobuf::GoogleOnceInit(&g_once_steammessages_3b6f50, &AddDescriptors_dep_153250);
}

// src: str "gcsdk_gcmessages.proto" (host.dll:0x1114b0, 119 B)
void __cdecl AddDescriptors_gcsdk_gcmessages_Impl() {
    InitDefaults_gcsdk_gcmessages_10a4b0();
    InternalAddGeneratedFile_232920(g_rawDesc_gcsdk_gcmessages_3255d0, 0x1fc7);
    InternalRegisterGeneratedFile_1f3470("gcsdk_gcmessages.proto", &AssignDescriptors_gcsdk_gcmessages_111490);
    ::google::protobuf::GoogleOnceInit(&g_once_steammessages_3b6f50, &AddDescriptors_dep_153250);
}

// src: str "dac_gcmessages_common.proto" (host.dll:0x0ada00, 184 B)
void __cdecl AddDescriptors_dac_gcmessages_common_Impl() {
    InitDefaults_dac_gcmessages_common_0aa920();
    InternalAddGeneratedFile_232920(g_rawDesc_dac_gcmessages_common_30cb80, 0x1e68);
    InternalRegisterGeneratedFile_1f3470("dac_gcmessages_common.proto", &AssignDescriptors_dac_gcmessages_common_0ad9e0);
    ::google::protobuf::GoogleOnceInit(&g_once_steammessages_3b6f50, &AddDescriptors_dep_153250);
    ::google::protobuf::GoogleOnceInit(&g_once_dep_3b6998, &AddDescriptors_dep_0cf4e0);
}

// src: str "dac_gamemessages.proto" (host.dll:0x043d50, 246 B)
void __cdecl AddDescriptors_dac_gamemessages_Impl() {
    InitDefaults_dac_gamemessages_034900();
    InternalAddGeneratedFile_232920(g_rawDesc_dac_gamemessages_3014f0, 0x78bd);
    InternalRegisterGeneratedFile_1f3470("dac_gamemessages.proto", &AssignDescriptors_dac_gamemessages_043d30);
    ::google::protobuf::GoogleOnceInit(&g_once_steammessages_3b6f50, &AddDescriptors_dep_153250);
    ::google::protobuf::GoogleOnceInit(&g_once_dac_gcmessages_common_3b6720, &AddDescriptors_dac_gcmessages_common_Impl);
    ::google::protobuf::GoogleOnceInit(&g_once_dep_3b72c8, &AddDescriptors_dep_18f080);
}
