// tier1/convar.cpp - CCommand tokenizer (part of the convar translation unit).
// src: str "CCommand::Tokenize: Encountered command which overflows the tokenizer buffer.. Skipping!\n",
//      str "CCommand::Tokenize: Encountered command which overflows the argument buffer.. Clamped!\n";
//      public Source SDK tier1/convar.cpp (CCommand::Tokenize, CCommand::Reset).
// Recipe: tier1 area, toolset 14.29.30148 valve /Ob3 /fp:fast.

#include "../../include/source2/client_command_args.h"
#include "../../include/source2/tier1/characterset.h"
#include "../../include/source2/tier1/utlbuffer.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
}

// src: public SDK tier1/convar.cpp (the default break set CCommand::CCommand builds from "{}()':");
//      server.dll 0x125b0d0, client.dll (same use in the twin).
static characterset_t s_BreakSet;

// src: server.dll 0xbdc430 / client.dll twin
bool CCommand::Tokenize(const char* pCommand, characterset_t* pBreakSet) {
    Reset();
    if (!pCommand || !pCommand[0])
        return false;

    // Use default break set
    if (!pBreakSet) {
        pBreakSet = &s_BreakSet;
    }

    // Copy the current command into a temp buffer
    // NOTE: This is here to avoid the pointers returned by DequeueNextCommand
    // to become invalid by calling AddText. Is there a way we can avoid the memcpy?
    int nLen = (int)strlen(pCommand);
    if (nLen >= COMMAND_MAX_LENGTH - 1) {
        Warning("CCommand::Tokenize: Encountered command which overflows the tokenizer buffer.. Skipping!\n");
        return false;
    }

    memcpy(m_pArgSBuffer, pCommand, nLen + 1);

    // Parse the current command into the current command buffer
    CUtlBuffer bufParse(m_pArgSBuffer, nLen, CUtlBuffer::TEXT_BUFFER | CUtlBuffer::READ_ONLY);
    int nArgvBufferSize = 0;
    while (bufParse.IsValid() && (m_nArgc < COMMAND_MAX_ARGC)) {
        char* pArgvBuf = &m_pArgvBuffer[nArgvBufferSize];
        int nMaxLen = COMMAND_MAX_LENGTH - nArgvBufferSize;
        int nStartGet = bufParse.TellGet();
        int nSize = bufParse.ParseToken(pBreakSet, pArgvBuf, nMaxLen);
        if (nSize < 0)
            break;

        // Check for overflow condition
        if (nMaxLen == nSize) {
            Reset();
            return false;
        }

        if (m_nArgc == 1) {
            // Deal with the case where the arguments were quoted
            m_nArgv0Size = bufParse.TellGet();
            bool bFoundEndQuote = m_pArgSBuffer[m_nArgv0Size - 1] == '\"';
            if (bFoundEndQuote) {
                --m_nArgv0Size;
            }
            m_nArgv0Size -= nSize;

            // The StartGet check is to handle this case: "foo"bar
            // which will parse into 2 different args. ArgS should point to bar.
            bool bFoundStartQuote = (m_nArgv0Size > nStartGet) && (m_pArgSBuffer[m_nArgv0Size - 1] == '\"');
            if (bFoundStartQuote) {
                --m_nArgv0Size;
            }
        }

        m_ppArgv[m_nArgc++] = pArgvBuf;
        if (m_nArgc >= COMMAND_MAX_ARGC) {
            Warning("CCommand::Tokenize: Encountered command which overflows the argument buffer.. Clamped!\n");
        }

        nArgvBufferSize += nSize + 1;

        if (nArgvBufferSize >= COMMAND_MAX_LENGTH)
            break;
    }

    return true;
}

// src: client.dll 0xbf9960 (one caller, client.dll 0x7ce48d). A copy re-tokenizes the other command's string, so
//      the argv pointers refer to this object's own buffers.
CCommand& CCommand::operator=(const CCommand& src) {
    if (&src != this) {
        Tokenize(src.GetCommandString());
    }
    return *this;
}
