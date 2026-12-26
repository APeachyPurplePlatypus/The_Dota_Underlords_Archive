// src: str `C:\buildworker\dac_rel_win64\build\src\common\protobuf_helpers.cpp` line 0x37;
//      host.dll:0x1b0630, server.dll:0x6d5790, client.dll:0x5b7890 (CProtobufLogHandler::LogHandler; 3-DLL shared)
// Reconstructed Source 2 Translation Unit: common/protobuf_helpers.cpp (LogHandler),
// using real <string>, real vendor google/protobuf/stubs/logging.h, and frozen tier0/tier1 headers read-only.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/vendor/protobuf-3.5.1/src`).

#include <string>
#include "google/protobuf/stubs/logging.h"
#include "source2/gameeventmanager.h"
#include "source2/tier1/utlmemory.h"

void CProtobufLogHandler_LogHandler(
    google::protobuf::LogLevel level,
    const char* filename,
    int line,
    const std::string& message) {
    switch (level) {
    case google::protobuf::LOGLEVEL_INFO:
    case google::protobuf::LOGLEVEL_WARNING:
        DevMsg("Protobuf: %s(%d): %s\n", filename, line, message.c_str());
        break;
    case google::protobuf::LOGLEVEL_ERROR:
        Warning("Protobuf: %s(%d): %s\n", filename, line, message.c_str());
        break;
    case google::protobuf::LOGLEVEL_FATAL:
        UTL_ERROR(
            "C:\\buildworker\\dac_rel_win64\\build\\src\\common\\protobuf_helpers.cpp",
            0x37,
            "CProtobufLogHandler::LogHandler",
            "Protobuf: %s(%d): %s\n",
            filename,
            line,
            message.c_str());
        break;
    }
}
