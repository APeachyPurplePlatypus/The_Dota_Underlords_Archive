// src: RTTI CDAC_Modifier_Dazzle_3star + schema CDAC_Modifier (0x840)
// server.dll RVA 0x175c20 (77 B)
// void CDAC_Modifier_Dazzle_3star::Init( CDAC_ModifierData *pData )

#include "../../include/source2/dac_modifier.h"

class CDAC_ModifierData
{
public:
	int   GetInt( const char *pName, int nDefault );
	float GetFloat( const char *pName, float flDefault );
};

class CDAC_Modifier_Dazzle_3star : public CDAC_Modifier
{
public:
	virtual void Init( CDAC_ModifierData *pData );

	int   m_nNeverDieRange;     // +0x840 <- "never_die_range"
	float m_flNeverDieDuration; // +0x844 <- "never_die_duration"
};
static_assert( offsetof( CDAC_Modifier_Dazzle_3star, m_nNeverDieRange ) == 0x840, "m_nNeverDieRange offset" );
static_assert( offsetof( CDAC_Modifier_Dazzle_3star, m_flNeverDieDuration ) == 0x844, "m_flNeverDieDuration offset" );

void CDAC_Modifier_Dazzle_3star::Init( CDAC_ModifierData *pData )
{
	m_nNeverDieRange = pData->GetInt( "never_die_range", 0 );
	m_flNeverDieDuration = pData->GetFloat( "never_die_duration", 0.0f );
}
