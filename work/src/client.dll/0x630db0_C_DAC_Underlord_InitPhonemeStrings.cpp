#include "source2/client_dac_underlord.h"
#include "source2/flexscene_filesystem.h"
#include "source2/navlib_p20.h"

// src: guess - C_BaseFlex slot 261, "phonemes", "%s_weak", "%s_strong".
void C_DAC_Underlord::InitPhonemeStrings()
{
    const auto* pModel = static_cast<const CStudioHdr*>(GetModel());
    if (!pModel)
        return;

    char modelName[260];
    char phonemes[260];
    const char* pszModelName = pModel->pszName();
    _V_StripExtension(pszModelName, modelName, sizeof(modelName));
    V_snprintf(phonemes, sizeof(phonemes), "phonemes");

    if (FindUnderlordExpressionFile(this, phonemes)) {
        m_PhonemeClasses[1].m_sClassName = phonemes;
        m_PhonemeClasses[1].m_bRequired = true;
        m_PhonemeClasses[1].m_bBasechecked = false;
        m_PhonemeClasses[0].m_sClassName.Format("%s_weak", phonemes);
        m_PhonemeClasses[0].m_bBasechecked = false;
        m_PhonemeClasses[2].m_sClassName.Format("%s_strong", phonemes);
        m_PhonemeClasses[2].m_bBasechecked = false;
    } else {
        m_PhonemeClasses[1].m_sClassName = "phonemes";
        m_PhonemeClasses[1].m_bRequired = true;
        m_PhonemeClasses[1].m_bBasechecked = false;
        m_PhonemeClasses[0].m_sClassName.Format("%s_weak", "phonemes");
        m_PhonemeClasses[0].m_bBasechecked = false;
        m_PhonemeClasses[2].m_sClassName.Format("%s_strong", "phonemes");
        m_PhonemeClasses[2].m_bBasechecked = false;
    }
}
