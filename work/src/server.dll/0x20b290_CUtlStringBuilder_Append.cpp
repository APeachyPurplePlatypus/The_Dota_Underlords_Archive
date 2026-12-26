#include "source2/tier1/utlstringbuilder.h"

// src: public/tier1/utlstring.h - append a counted string, retaining existing text on growth.
void CUtlStringBuilder::Append( const char *pchAddition, size_t cbLen )
{
    if ( !pchAddition || !*pchAddition || !cbLen )
        return;

    if ( IsEmpty() )
    {
        SetDirect( pchAddition, cbLen );
        return;
    }

    size_t nOldLength = Length();
    char *pszString = PrepareBuffer( nOldLength + cbLen, true );
    if ( pszString )
        memcpy( pszString + nOldLength, pchAddition, cbLen );
}
