#pragma once
// SpecialPedVoice: one row of the table at 0x936b28 (45 rows, one per special ped model name of the table at
// 0x936798): the fixed voice of that model. Name from gta-reversed's gSpecialPedVoiceLookup (a tuple of voice,
// ped audio type, is-female) read by GetVoiceAndTypeForSpecialPed (0x4ef030 here); 0xffff = no fixed voice.
struct SpecialPedVoice {
    unsigned short m_VoiceID;      // +0x0 (stored in CAEPedSpeechAudioEntity::m_VoiceID)
    unsigned short m_PedAudioType; // +0x2 (stored in m_PedAudioType)
    unsigned char m_IsFemale;      // +0x4 (stored in m_IsFemale)
    char pad_5;                    // +0x5
};
typedef char SpecialPedVoice_size_check[sizeof(SpecialPedVoice) == 6 || sizeof(void*) != 4 ? 1 : -1];
