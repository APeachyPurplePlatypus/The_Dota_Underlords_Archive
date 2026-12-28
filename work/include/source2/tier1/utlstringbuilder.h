#pragma once
// tier1/utlstring.h (public Source SDK 2013): class CUtlStringBuilder, the small-buffer string of tier1.
// src: public/tier1/utlstring.h + tier1/utlstring.cpp (Source SDK 2013), text kept; the asserts are compiled out and
//      malloc / realloc / free are the g_pMemAlloc calls the release build makes (IMemAlloc slots 1 / 3 / 5).
//      Byte-identical from this text: CUtlStringBuilder::InternalPrepareBuffer server.dll:0xbdd3e0 / client.dll:0xbf72b0
//      (527 B), CUtlStringBuilder::Data::SetError server.dll:0xbddd40 / client.dll:0xbf7db0 (139 B, MoveToHeap expanded).
//      Layout from those bodies: 20-byte union, heap pointer +0x00, length +0x08, capacity +0x0c, sentinel / bytes-left
//      byte +0x13 (0x80 heap, 0x40 error), 19 characters in place.
// Members declared here without an inline body below (Format, Append, Replace, ...) are the public declarations only:
// their shipped forms are not reconstructed yet.

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

#include "../tier0_memalloc_iface.h"
#include "../tier0/basetypes.h"

// src: public/tier0/basetypes.h (Source SDK 2013)
const int k_nMillion = 1000000;

class CUtlStringBuilder
{
public:
    CUtlStringBuilder();
    CUtlStringBuilder( const char *pchString );
    CUtlStringBuilder( CUtlStringBuilder const &string );
    explicit CUtlStringBuilder( size_t nPreallocateBytes );
    //CUtlStringBuilder( const CUtlStringResult &strMoveSource );
    //explicit CUtlStringBuilder( IFillStringFunctor& func );
    ~CUtlStringBuilder();

    // operator=
    CUtlStringBuilder &operator=( const CUtlStringBuilder &src );
    CUtlStringBuilder &operator=( const char *pchString );
    //CUtlStringBuilder &operator=( const CUtlStringResult &strMoveSource );

    // operator==
    bool operator==( CUtlStringBuilder const &src ) const;
    bool operator==( const char *pchString ) const;

    // operator!=
    bool operator!=( CUtlStringBuilder const &src ) const;
    bool operator!=( const char *pchString ) const;

    // operator </>, performs case sensitive comparison
    bool operator<( const CUtlStringBuilder &val ) const;
    bool operator<( const char *pchString ) const;
    bool operator>( const CUtlStringBuilder &val ) const;
    bool operator>( const char *pchString ) const;

    // operator+=
    CUtlStringBuilder &operator+=( const char *rhs );

    // is valid?
    bool IsValid() const;

    // gets the string
    // never returns NULL, use IsValid() to see if it's never been set
    const char *String() const;
    const char *Get() const { return String(); }
    operator const char *() const { return String(); }

    // returns the string directly (could be NULL)
    // useful for doing inline operations on the string
    char *Access() 
    {
        // aggressive warning that there has been a bad error;
        // probably should not be retrieving the string by pointer.

        if ( !IsValid() || ( Capacity() == 0 ) ) 
            return NULL;

        return m_data.Access(); 
    }

    // return false if capacity can't be set. If false is returned,
    // the error state is set.
    bool EnsureCapacity( size_t nLength );

    // append in-place, causing a re-allocation
    void Append( const char *pchAddition );
    void Append( const char *pchAddition, size_t cbLen );
    void Append( const CUtlStringBuilder &str ) { Append( str.String(), str.Length() ); }
    //void Append( IFillStringFunctor& func );
    void AppendChar( char ch ) { Append( &ch, 1 ); }
    void AppendRepeat( char ch, int cCount );

    // sets the string
    void SetValue( const char *pchString );
    void Set( const char *pchString );
    void Clear() { m_data.Clear(); }
    void SetPtr( char *pchString );
    void SetPtr( char *pchString, size_t nLength );
    void Swap( CUtlStringBuilder &src );

    // If you want to take ownership of the ptr, you can use this. So for instance if you had 
    // a CUtlString you wanted to move it to a CUtlStringConst without making a copy, you 
    // could do: CUtlStringConst strConst( strUtl.Detach() );
    // Also used for fast temporaries when a string that does not need to be retained is being 
    // returned from a func. ie: return (str.Detach());
    // All strings in this file can take a CUtlStringResult as a constructor parm and will take ownership directly.
    //CUtlStringResult Detach();

    // Set directly and don't look for a null terminator in pValue.
    // nChars is the string length. "abcd" nChars==3 would copy and null
    // terminate "abc" in the string object.
    void SetDirect( const char *pchString, size_t nChars );

    // Get the length of the string in characters.
    size_t Length() const;
    bool IsEmpty() const;
    size_t Capacity() const { return m_data.Capacity(); } // how much room is there to scribble

    // Format like sprintf.
    size_t Format( const char *pFormat, ... );
    // format, then append what we crated in the format
    size_t AppendFormat( const char *pFormat, ... );

    // replace a single character with another, returns hit count
    size_t Replace( char chTarget, char chReplacement );

    // replace a string with another string, returns hit count
    // replacement string might be NULL or "" to remove target substring
    size_t Replace( const char *pstrTarget, const char *pstrReplacement );
    size_t ReplaceCaseless( const char *pstrTarget, const char *pstrReplacement );

    size_t ReplaceFastCaseless( const char* pstrTarget, const char* pstrReplacement );

    // replace a sequence of characters at a given point with a new string
    // replacement string might be NULL or "" to remove target substring
    bool ReplaceAt( size_t nIndex, size_t nOldChars, const char *pNewStr, size_t nNewChars = SIZE_MAX );
    
    ptrdiff_t IndexOf( const char *pstrTarget ) const;

    // remove whitespace from the string; anything that is isspace()
    size_t RemoveWhitespace( );

    // trim whitepace from the beginning and end of the string
    size_t TrimWhitespace( );

    // Allows setting the size to anything under the current
    // capacity.  Typically should not be used unless there was a specific
    // reason to scribble on the string. Will not touch the string contents,
    // but will append a NULL. Returns true if the length was changed.
    bool SetLength( size_t nLen );

    // Take responsibility for the string. May cause a heap alloc.
    char *TakeOwnership( size_t *pnLen, size_t *pnCapacity );

    // For operations that are long and/or complex - if something fails
    // along the way, the error will be set and can be queried at the end.
    // The string is undefined in the error state, but will likely hold the
    // last value before the error occurred.  The string is cleared
    // if ClearError() is called.  The error can be set be the user, and it
    // will also be set if a dynamic allocation fails in string operations
    // where it needs to grow the capacity.
    void SetError()            { m_data.SetError(true); }
    void ClearError()        { m_data.ClearError(); }
    bool HasError() const    { return m_data.HasError(); }

#ifdef DBGFLAG_VALIDATE
    void Validate( CValidator &validator, const char *pchName );    // validate our internal structures
#endif // DBGFLAG_VALIDATE

    size_t VFormat( const char *pFormat, va_list args );
    size_t VAppendFormat( const char *pFormat, va_list args );
    void Truncate( size_t nChars );

    // Access() With no assertion check - should only be used for tests
    char *AccessNoAssert() 
    {
        if ( !IsValid() ) 
            return NULL;
        return m_data.Access(); 
    }

    // SetError() With no assertion check - should only be used for tests
    void SetErrorNoAssert() { m_data.SetError(false); }

private:
    size_t ReplaceInternal( const char *pstrTarget, const char *pstrReplacement, const char *pfnCompare(const char*, const char*)  );
    operator bool () const    { return IsValid(); }

    // nChars is the number of characters you want, NOT including the null
    char *PrepareBuffer( size_t nChars, bool bCopyOld = false, size_t nMinCapacity = 0 )
    {
        char *pszString = NULL;
        size_t nCapacity = m_data.Capacity();
        if ( ( nChars <= nCapacity ) && ( nMinCapacity <= nCapacity ) )
        {
            // early out leaving it all alone, just update the length,
            // even if it shortens an existing heap string to a width
            // that would fit in the stack buffer.
            pszString = m_data.SetLength( nChars );

            // SetLength will have added the null. Pointer might
            // be NULL if there is an error state and no buffer

            return pszString;
        }

        if ( HasError() )
            return NULL;

        // Need to actually adjust the capacity
        return InternalPrepareBuffer( nChars, bCopyOld, Max( nChars, nMinCapacity ) );
    }

    char *InternalPrepareBuffer( size_t nChars, bool bCopyOld, size_t nMinCapacity );

    template <typename T>
    void Swap( T &p1, T &p2 )
    {
        T t = p1;
        p1 = p2;
        p2 = t;
    }

    // correct for 32 or 64 bit
    static const uint8_t MAX_STACK_STRLEN = (sizeof(void*)==4 ? 15 : 19 );
    enum 
    {  
        // Note: If it's ever desired to have the embedded string be larger than
        // 63 (0x40-1), just make the sentinal 0xFF, and the error something (0xFF also
        // is fine).  Then shrink the scrap size by 1 and add a uint8_t for the error state.
        // The error byte is only valid if the heap is on (already have that restriction).
        // and then embedded strings can get back to being up to 254.  It's not done this
        // way now just to make the tests for IsHeap()/HasError() faster since they
        // are often both tested together the compiler can do nice bit test optimizations.
        STRING_TYPE_SENTINEL = 0x80,
        STRING_TYPE_ERROR = 0x40
    }; // if Data.Stack.BytesLeft() or Data.Heap.sentinel == this value, data is in heap

    union Data
    {
        struct _Heap
        {    // 16 on 32 bit, sentinel == 0xff if Heap is the active union item
        private:
            char *m_pchString;
            uint32_t m_nLength;
            uint32_t m_nCapacity; // without trailing null; ie: m_pchString[m_nCapacity] = '\0' is not out of bounds
            uint8_t  scrap[3];
            uint8_t  sentinel;
        public:
            friend union Data;
            friend char *CUtlStringBuilder::InternalPrepareBuffer(size_t, bool, size_t);
        } Heap;

        struct _Stack
        {
        private:
            // last byte is doing a hack double duty.  It holds how many bytes 
            // are left in the string; so when the string is 'full' it will be
            // '0' and thus suffice as the terminating null.  This is why
            // we hold remaining chars instead of 'string length'
            char m_szString[MAX_STACK_STRLEN+1];
        public:
            uint8_t BytesLeft() const { return (uint8_t)(m_szString[MAX_STACK_STRLEN]); }
            void SetBytesLeft( char n ) { m_szString[MAX_STACK_STRLEN] = n; }

            friend char *CUtlStringBuilder::InternalPrepareBuffer(size_t, bool, size_t);
            friend union Data;
        } Stack;

        // set to a clear state without looking at the current state
        void Construct() 
        {
            Stack.m_szString[0] = '\0'; 
            Stack.SetBytesLeft( MAX_STACK_STRLEN ); 
        }

        // If we have heap allocated data, free it
        void FreeHeap()
        {
            if ( IsHeap() && Heap.m_pchString ) 
                g_pMemAlloc->Free( Heap.m_pchString );
        }

        // Back to a clean state, but retain the error state.
        void Clear() 
        {
            if ( HasError() )
                return;

            FreeHeap();
            Heap.m_pchString = NULL;

            Construct();
        }

        bool IsHeap() const { return ( (Heap.sentinel & STRING_TYPE_SENTINEL) != 0 ); }

        char *Access() { return IsHeap() ? Heap.m_pchString : Stack.m_szString; }
        const char *String() const { return IsHeap() ? Heap.m_pchString : Stack.m_szString; }

        size_t Length() const { return IsHeap() ? Heap.m_nLength : ( MAX_STACK_STRLEN - Stack.BytesLeft() ); }
        bool IsEmpty() const 
        {
            if ( IsHeap() )
                return Heap.m_nLength == 0;
            else
                return Stack.BytesLeft() == MAX_STACK_STRLEN; // empty if all the bytes are available
        }

        size_t Capacity() const { return IsHeap() ? Heap.m_nCapacity : MAX_STACK_STRLEN; }

        // Internally the code often needs the char * after setting the length, so
        // just return it from here for conveniences.
        char *SetLength( size_t nChars );

        // Give the string away and set to an empty state
        char *TakeOwnership( size_t &nLen, size_t &nCapacity )
        {
            MoveToHeap();

            if ( HasError() )
            {
                nLen = 0;
                nCapacity = 0;
                return NULL;
            }

            nLen = Heap.m_nLength;
            nCapacity = Heap.m_nCapacity;
            char *psz = Heap.m_pchString;
            Construct();
            return psz;
        }

        void SetPtr( char *pchString, size_t nLength );

        // Set the string to an error state
        void SetError( bool bEnableAssert );

        // clear the error state and reset the string
        void ClearError();

        // If string is in the heap and the error bit is set in the sentinel
        // the error state is true.
        bool HasError() const { return IsHeap() && ( (Heap.sentinel & STRING_TYPE_ERROR) != 0 ); }

        // If it's stack based, get it to the heap and return if it is
        // successfully on the heap (or already was)
        bool MoveToHeap();

    private:
        //-----------------------------------------------------------------------------
        // Purpose: Needed facts for string class to work
        //-----------------------------------------------------------------------------
        void StaticAssertTests()
        {
            // If this fails when the heap sentinel and where the stack string stores its bytes left
            // aren't aliases.  This is needed so that regardless of how the 'sentinel' to mark
            // that the string is on the heap is set, it is set as expected on both sides of the union.
            static_assert( offsetof(_Heap, sentinel) == (offsetof(_Stack, m_szString) + MAX_STACK_STRLEN ) , "CUtlStringBuilder::Data layout");

            // Lots of code assumes it can look at m_data.Stack.m_nBytesLeft for an empty string; which
            // means that it will equal MAX_STACK_STRLEN.  Therefor it must be a different value than
            // the STRING_TYPE_SENTINEL which will be set if the string is in the heap.
            static_assert( MAX_STACK_STRLEN < STRING_TYPE_SENTINEL , "CUtlStringBuilder::Data layout");
            static_assert( MAX_STACK_STRLEN < STRING_TYPE_ERROR , "CUtlStringBuilder::Data layout");

            // this is a no brainer, and I don't know anywhere in the world this isn't true,
            // but this code does take this dependency.
            static_assert( 0 == '\0', "CUtlStringBuilder::Data layout");
        }
    };

private: // data
    Data m_data;

};

//-----------------------------------------------------------------------------
// Purpose: constructor
//-----------------------------------------------------------------------------
inline CUtlStringBuilder::CUtlStringBuilder()
{
    m_data.Construct();
}


//-----------------------------------------------------------------------------
// Purpose: constructor
//-----------------------------------------------------------------------------
inline CUtlStringBuilder::CUtlStringBuilder( size_t nPreallocateBytes ) 
{
    if ( nPreallocateBytes <= MAX_STACK_STRLEN )
    {
        m_data.Construct();
    }
    else
    {
        m_data.Construct();
        PrepareBuffer( 0, false, nPreallocateBytes );
    }
}


//-----------------------------------------------------------------------------
// Purpose: constructor
//-----------------------------------------------------------------------------
inline CUtlStringBuilder::CUtlStringBuilder( const char *pchString )
{
    m_data.Construct();
    SetDirect( pchString, pchString ? strlen( pchString ) : 0 );
}


//-----------------------------------------------------------------------------
// Purpose: constructor
//-----------------------------------------------------------------------------
inline CUtlStringBuilder::CUtlStringBuilder( CUtlStringBuilder const &string )
{
    m_data.Construct();
    SetDirect( string.String(), string.Length() );

    // attempt the copy before checking for error. On the off chance there
    // is data there that can be set, it will help with debugging.
    if ( string.HasError() )
        m_data.SetError( false );
}


//-----------------------------------------------------------------------------
// Purpose: destructor
//-----------------------------------------------------------------------------
inline CUtlStringBuilder::~CUtlStringBuilder()
{
    m_data.FreeHeap();
}


//-----------------------------------------------------------------------------
// Purpose: Pre-Widen a string to an expected length
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::EnsureCapacity( size_t nLength )
{
    return PrepareBuffer( Length(), true, nLength ) != NULL;
}


//-----------------------------------------------------------------------------
// Purpose: ask if the string has anything in it
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::IsEmpty() const
{
    return m_data.IsEmpty();
}

//-----------------------------------------------------------------------------
// Purpose: assignment
//-----------------------------------------------------------------------------
inline CUtlStringBuilder &CUtlStringBuilder::operator=( const char *pchString )
{
    SetDirect( pchString, pchString ? strlen( pchString ) : 0 );
    return *this;
}

//-----------------------------------------------------------------------------
// Purpose: assignment
//-----------------------------------------------------------------------------
inline CUtlStringBuilder &CUtlStringBuilder::operator=( CUtlStringBuilder const &src )
{
    if ( &src != this )
    {
        SetDirect( src.String(), src.Length() );
        // error propagate
        if ( src.HasError() )
            m_data.SetError( false );
    }

    return *this;
}


//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator==( CUtlStringBuilder const &src ) const
{
    return !strcmp( String(), src.String() );
}


//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator==( const char *pchString ) const
{
    return !strcmp( String(), pchString );
}

//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator!=( CUtlStringBuilder const &src ) const
{
    return !( *this == src );
}


//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator!=( const char *pchString ) const
{
    return !( *this == pchString );
}


//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator<( CUtlStringBuilder const &val ) const
{
    return operator<( val.String() );
}


//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator<( const char *pchString ) const
{
    return strcmp( String(), pchString ) < 0;
}

//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator>( CUtlStringBuilder const &val ) const
{
    return strcmp( String(), val.String() ) > 0;
}


//-----------------------------------------------------------------------------
// Purpose: comparison
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::operator>( const char *pchString ) const
{
    return strcmp( String(), pchString ) > 0;
}


//-----------------------------------------------------------------------------
// Return a string with this string and rhs joined together.
inline CUtlStringBuilder& CUtlStringBuilder::operator+=( const char *rhs )
{
    Append( rhs );
    return *this;
}


//-----------------------------------------------------------------------------
// Purpose: returns true if the string is not null
//-----------------------------------------------------------------------------
inline bool CUtlStringBuilder::IsValid() const
{
    return !HasError();
}


//-----------------------------------------------------------------------------
// Purpose: data accessor
//-----------------------------------------------------------------------------
inline const char *CUtlStringBuilder::String() const
{
    const char *pszString = m_data.String();
    if ( pszString )
        return pszString;

    // pszString can be NULL in the error state. For const char*
    // never return NULL.
    return "";
}


//-----------------------------------------------------------------------------
// Purpose: Sets the string to be the new value, taking a copy of it
//-----------------------------------------------------------------------------
inline void CUtlStringBuilder::SetValue( const char *pchString )
{
    size_t nLen = ( pchString ? strlen( pchString ) : 0 );
    SetDirect( pchString, nLen );
}


//-----------------------------------------------------------------------------
// Purpose: Set directly and don't look for a null terminator in pValue.
//-----------------------------------------------------------------------------
inline void CUtlStringBuilder::SetDirect( const char *pchSource, size_t nChars )
{
    if ( HasError() )
        return;

    if ( m_data.IsHeap() && Get() == pchSource )
        return;

    if ( !pchSource || !nChars )
    {
        m_data.Clear();
        return;
    }

    char *pszString = PrepareBuffer( nChars );

    if ( pszString )
    {
        memcpy( pszString, pchSource, nChars );
        // PrepareBuffer already allocated space for the terminating null, 
        // and inserted it for us. Make sure we didn't clobber it.
        // Also assign it anyways so we don't risk the caller having a buffer
        // running into random bytes.
    }
}


//-----------------------------------------------------------------------------
// Purpose: Sets the string to be the new value, taking a copy of it
//-----------------------------------------------------------------------------
inline void CUtlStringBuilder::Set( const char *pchString )
{
    SetValue( pchString );
}


//-----------------------------------------------------------------------------
// Purpose: Sets the string to be the new value, taking ownership of the pointer
//-----------------------------------------------------------------------------
inline void CUtlStringBuilder::SetPtr( char *pchString )
{
    size_t nLength = pchString ? strlen( pchString ) : 0;
    SetPtr( pchString, nLength );
}

//-----------------------------------------------------------------------------
// Purpose: Sets the string to be the new value, taking ownership of the pointer
//            This API will clear the error state if it was set.
//-----------------------------------------------------------------------------
inline void CUtlStringBuilder::SetPtr( char *pchString, size_t nLength )
{
    m_data.Clear();

    if ( !pchString || !nLength )
    {
        if ( pchString )
            g_pMemAlloc->Free( pchString ); // we don't hang onto empty strings.
        return;
    }

    m_data.SetPtr( pchString, nLength );
}

//-----------------------------------------------------------------------------
// Purpose: return the conceptual 'strlen' of the string.
//-----------------------------------------------------------------------------
inline size_t CUtlStringBuilder::Length() const
{
    return m_data.Length();
}

//-----------------------------------------------------------------------------
// Purpose: append a string in-place
// src: public Source SDK 2013 tier1/utlstring.h CUtlStringBuilder::Append; client.dll:0xb87c31, 0xb88064
//-----------------------------------------------------------------------------
inline void CUtlStringBuilder::Append( const char *pchAddition )
{
    if ( pchAddition && *pchAddition )
    {
        size_t cbLen = static_cast<int>( strlen( pchAddition ) );
        if ( !cbLen )
            return;

        if ( IsEmpty() )
        {
            SetDirect( pchAddition, cbLen );
            return;
        }

        size_t nOldLen = Length();
        char *pszString = PrepareBuffer( nOldLen + cbLen, true );
        if ( pszString )
            memcpy( pszString + nOldLen, pchAddition, cbLen );
    }
}

static_assert(sizeof(CUtlStringBuilder) == 0x18, "CUtlStringBuilder size");
