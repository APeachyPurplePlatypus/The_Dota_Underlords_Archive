// src: host.dll:0x1b1340 (str "EUnitKeyword_%s", dac_gamemessages.pb.h EUnitKeyword)
// src: guess - Look up an EUnitKeyword enum value by case-insensitive keyword suffix string.

#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <string>

#include <google/protobuf/stubs/once.h>
#include <google/protobuf/descriptor.h>
#include <google/protobuf/generated_enum_reflection.h>

extern "C" __declspec(dllimport) int V_vsnprintfWarnTrunc(char* pDest, int destLen, int maxLen, const char* pFormat, va_list args);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2);

enum EUnitKeyword {
    EUnitKeyword_Invalid = 0,
    EUnitKeyword_Void = 55
};

namespace protobuf_dac_5fgamemessages_2eproto {
extern ::google::protobuf::ProtobufOnceType g_assign_descriptors_once;
void protobuf_AssignDescriptors();
inline void protobuf_AssignDescriptorsOnce() {
    ::google::protobuf::GoogleOnceInit(&g_assign_descriptors_once, &protobuf_AssignDescriptors);
}
extern const ::google::protobuf::EnumDescriptor* file_level_enum_descriptors[10];
}

static inline bool EUnitKeyword_IsValid_Inline(int value) {
    switch (value) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31:
        case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
        case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
            return true;
        default:
            return false;
    }
}

static inline const ::google::protobuf::EnumDescriptor* EUnitKeyword_descriptor_Inline() {
    protobuf_dac_5fgamemessages_2eproto::protobuf_AssignDescriptorsOnce();
    return protobuf_dac_5fgamemessages_2eproto::file_level_enum_descriptors[0];
}

class CBufferStringBase {
public:
    virtual ~CBufferStringBase() = default;
    uint8_t m_bIsEmpty;
    char m_szFormatted[256];
    uint8_t m_reserved[3];
    int m_nLength;
};

class CFmtStr256 : public CBufferStringBase {
public:
    CFmtStr256(const char* pFormat, ...);
    const char* Access() const { return m_szFormatted; }
};

EUnitKeyword LookupUnitKeywordByName(const char* pszKeyword) {
    CFmtStr256 fmt("EUnitKeyword_%s", pszKeyword);
    for (int i = 0; i <= 55; ++i) {
        if (EUnitKeyword_IsValid_Inline(i)) {
            const ::std::string& name = ::google::protobuf::internal::NameOfEnum(
                EUnitKeyword_descriptor_Inline(), i);
            if (V_stricmp_fast(fmt.Access(), name.c_str()) == 0) {
                return (EUnitKeyword)i;
            }
        }
    }
    return EUnitKeyword_Invalid;
}
