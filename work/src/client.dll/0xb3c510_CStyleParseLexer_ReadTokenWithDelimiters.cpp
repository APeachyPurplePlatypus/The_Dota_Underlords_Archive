#include "source2/panorama_style_helpers_p20.h"

namespace panorama {

static bool IsStyleWhitespace(char c)
{
    switch (c) {
    case '\t':
    case '\n':
    case '\v':
    case '\f':
    case '\r':
    case ' ':
        return true;
    default:
        return false;
    }
}

static bool IsDelimiter(char c, const char* delimiters, unsigned count)
{
    for (unsigned i = 0; i < count; ++i) {
        if (delimiters[i] == c)
            return true;
    }
    return false;
}

// src: guess - read a CSS token, preserving quoted text and standalone delimiters.
bool CStyleParseLexer::ReadTokenWithDelimiters(char* output, unsigned capacity,
                                               const char* delimiters, unsigned count)
{
    output[0] = '\0';
    const bool trimTrailingSpace = !IsDelimiter(' ', delimiters, count);
    do {
        if (!m_Input.IsValid())
            break;
        m_Input.EatWhiteSpace();
    } while (ReadStyleComment(nullptr, 0));
    if (!m_Input.IsValid())
        return true;

    unsigned length = 0;
    bool singleQuoted = false;
    bool doubleQuoted = false;
    bool escaped = false;
    while (m_Input.IsValid()) {
        const bool wasEscaped = escaped;
        const char* next = static_cast<const char*>(m_Input.PeekGet(1, 0));
        if (!next)
            return false;
        const char c = *next;
        if (!c) {
            if (escaped || doubleQuoted || singleQuoted || !IsDelimiter(c, delimiters, count))
                return false;
            break;
        }
        if (c == '\\') {
            escaped = !escaped;
        } else if (escaped) {
            if (!singleQuoted && !doubleQuoted)
                return false;
            if (c != '"' && c != '\'')
                return false;
            escaped = false;
        } else if (c == '\'' && !doubleQuoted) {
            singleQuoted = !singleQuoted;
        } else if (c == '"' && !singleQuoted) {
            doubleQuoted = !doubleQuoted;
        } else if (!singleQuoted && !doubleQuoted &&
                   ((IsStyleWhitespace(c) && !trimTrailingSpace) || IsDelimiter(c, delimiters, count))) {
            if (!length) {
                output[length++] = c;
                m_Input.SeekGet(CUtlBuffer::SEEK_CURRENT, 1);
            }
            if (trimTrailingSpace) {
                while (length && IsStyleWhitespace(output[length - 1]))
                    --length;
            }
            break;
        }
        if (c != '\\' || wasEscaped) {
            if (capacity - 1 < length)
                return false;
            output[length++] = c;
        }
        m_Input.SeekGet(CUtlBuffer::SEEK_CURRENT, 1);
    }
    output[length] = '\0';
    return true;
}

} // namespace panorama
