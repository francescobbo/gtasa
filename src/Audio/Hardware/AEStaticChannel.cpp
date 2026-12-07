#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AESmoothFadeThread.h"
// AEStaticChannel.cpp (name inferred from class), units.txt row 0x4fcb00-0x4fd1b1: CAEStaticChannel (RTTI).
#include <dsound.h>
#include <string.h>
#include "AEAudioChannel.h"
#include "Timer.h"

// the DirectSound 3D buffer interface id {279AFA86-4981-11CE-A521-0020AF0BE560}
const GUID gIID_IDirectSound3DBuffer = {0x279afa86, 0x4981, 0x11ce, {0xa5, 0x21, 0x00, 0x20, 0xaf, 0x0b, 0xe5, 0x60}}; // 0x8a27ac

// 0x4fcb00
CAEStaticChannel::CAEStaticChannel(IDirectSound8* directSound, short channelId, bool hardwareMixAvailable, int sampleRate, unsigned short bitsPerSample)
    : CAEAudioChannel(directSound, channelId, sampleRate, bitsPerSample) {
    m_bOverwriteIntroWhenWrapped = 0;
    m_bShouldPlay = 0;
    m_bHardwareMixAvailable = hardwareMixAvailable;
}

// 0x4fcb40
CAEStaticChannel::~CAEStaticChannel() {
    if (m_pBuffer)
        --gNumSoundChannelsUsed;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (m_pDirectSound3DBuffer)
        m_pDirectSound3DBuffer->Release();
    m_pDirectSound3DBuffer = 0;
}

// Stage playback at the requested offset; a zero frequency factor keeps it paused.
// 0x4fcbd0
void CAEStaticChannel::Play(int startOffsetMs, int flags, float frequencyFactor) {
    if ((!m_bLooped || !m_nLoopStartOffset) && (short)startOffsetMs) {
        m_pBuffer->SetCurrentPosition(ConvertFromMsToBytes((short)startOffsetMs));
        m_bNeedFade = 1;
    } else
        m_bNeedFade = 0;
    m_bShouldPlay = 1;
    m_bPaused = frequencyFactor == 0.0f;
}

// 0x4fcc40
bool CAEStaticChannel::SetAudioBuffer(void* sampleData, unsigned dataSize, short soundId, short bankSlotId, short loopOffset, unsigned short sampleRate) {
    int startOffset = 0;
    if (!dataSize || !sampleRate)
        return false;
    if (m_pBuffer)
        gNumSoundChannelsUsed--;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (m_pDirectSound3DBuffer)
        m_pDirectSound3DBuffer->Release();
    m_pSampleData = sampleData;
    m_nSoundId = soundId;
    m_nBankSlotId = bankSlotId;
    m_pDirectSound3DBuffer = 0;
    m_nLoopStartOffset = 0;
    m_nLoopEndOffset = 0;
    m_bLooped = 0;
    m_bOverwriteIntroWhenWrapped = 0;
    m_bPaused = 0;
    m_nTotalLoops = 0;
    m_nLengthInBytes = dataSize;
    if (loopOffset != -1) {
        m_bLooped = 1;
        m_nLoopStartOffset = ((int)loopOffset << 4) >> 3;
        m_nLoopEndOffset = dataSize;
    }
    DSBUFFERDESC bufferDesc;
    if (!m_bLooped || !m_nLoopStartOffset) {
        m_nTotalBufferSize = bufferDesc.dwBufferBytes = dataSize;
    } else {
        unsigned targetBufferSize = m_nLoopEndOffset;
        unsigned loopLength = targetBufferSize - m_nLoopStartOffset;
        m_nLoopLengthBytes = loopLength;
        if (targetBufferSize < 24000)
            targetBufferSize = 24000;
        unsigned loopCount = targetBufferSize / loopLength + 1;
        m_nTotalLoops = loopCount;
        m_nTotalBufferSize = bufferDesc.dwBufferBytes = loopCount * loopLength;
    }
    bufferDesc.dwSize = sizeof(bufferDesc);
    // Matching: select LOCHARDWARE (4) or LOCSOFTWARE (8) arithmetically.
    bufferDesc.dwFlags = (m_bHardwareMixAvailable == 0) * DSBCAPS_LOCHARDWARE + (DSBCAPS_LOCHARDWARE | DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRL3D | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLVOLUME);
    bufferDesc.dwReserved = 0;
    bufferDesc.lpwfxFormat = &m_format;
    bufferDesc.guid3DAlgorithm = gGuidNull;
    m_format.cbSize = 0;
    m_format.nChannels = 1;
    m_format.wBitsPerSample = 16;
    m_format.nAvgBytesPerSec = sampleRate * 2;
    m_format.nBlockAlign = 2;
    m_format.nSamplesPerSec = sampleRate;
    m_format.wFormatTag = WAVE_FORMAT_PCM;
    m_nOriginalFrequency = sampleRate;
    m_nFrequency = sampleRate;
    if (((IDirectSound*)m_pDirectSound)->CreateSoundBuffer(&bufferDesc, &m_pBuffer, 0) < 0)
        return false;
    gNumSoundChannelsUsed++;
    void* lockedData;
    DWORD lockedBytes;
    if (m_pBuffer->Lock(0, m_nLengthInBytes, &lockedData, &lockedBytes, 0, 0, DSBLOCK_ENTIREBUFFER) < 0) {
        if (m_pBuffer)
            m_pBuffer->Release();
        m_pBuffer = 0;
        return false;
    }
    unsigned introLength = m_nLoopStartOffset;
    if (!introLength) {
        memcpy(lockedData, (void*)m_pSampleData, dataSize);
        if (dataSize < m_nLengthInBytes)
            memset((char*)lockedData + dataSize, 0, m_nLengthInBytes - dataSize);
        m_bOverwriteIntroWhenWrapped = 0;
    } else {
        startOffset = m_nTotalBufferSize - introLength;
        memcpy((char*)lockedData + startOffset, (void*)m_pSampleData, introLength);
        unsigned short numLoopsCoverIntro = (unsigned short)(m_nLoopStartOffset / m_nLoopLengthBytes) + 1;
        m_nNumLoopsCoverIntro = numLoopsCoverIntro;
        m_nIntroOverwriteOffset = m_nTotalBufferSize - numLoopsCoverIntro * m_nLoopLengthBytes;
        if (m_nTotalLoops != numLoopsCoverIntro) {
            unsigned loopIndex = 0;
            do {
                memcpy((char*)lockedData + loopIndex * m_nLoopLengthBytes, (char*)m_pSampleData + m_nLoopStartOffset, m_nLoopLengthBytes);
                loopIndex = (loopIndex + 1) & 0xffff;
            } while (loopIndex < m_nTotalLoops - m_nNumLoopsCoverIntro);
        }
        m_nIntroLengthMs = (short)ConvertFromBytesToMS(m_nLoopStartOffset);
        m_bOverwriteIntroWhenWrapped = 1;
    }
    m_pBuffer->Unlock(lockedData, lockedBytes, 0, 0);
    m_pBuffer->SetCurrentPosition(startOffset);
    m_pBuffer->QueryInterface(gIID_IDirectSound3DBuffer, (void**)&m_pDirectSound3DBuffer);
    m_fVolume = -100.0f;
    m_pBuffer->SetVolume(-10000);
    return true;
}

// starts the buffer (faded in from -100 dB when it was positioned by Play)
// 0x4fcf50
void CAEStaticChannel::SynchPlayback() {
    IDirectSoundBuffer* buffer = m_pBuffer;
    if (buffer && m_bShouldPlay && !m_bPaused) {
        if (m_bNeedFade) {
            buffer->SetVolume(-10000);
            if (!gVolumeFader.Fade(m_pBuffer, m_fVolume, -2, 0))
                m_pBuffer->SetVolume((LONG)(m_fVolume * 100.0));
        }
        m_pBuffer->Play(0, 0, m_bLooped != 0);
        m_nSyncTime = gTimeMs;
        m_bShouldPlay = 0;
    }
}

// after the intro has played, its part of the buffer becomes loop copies; a finished buffer is freed
// 0x4fcfe0
void CAEStaticChannel::Service() {
    if (m_pBuffer) {
        IDirectSoundBuffer* buffer = m_pBuffer;
        if (m_bOverwriteIntroWhenWrapped && (unsigned)(gTimeMs - m_nSyncTime) > m_nIntroLengthMs) {
            void* lockedData;
            DWORD lockedBytes;
            buffer->Lock(m_nIntroOverwriteOffset, m_nLoopLengthBytes, &lockedData, &lockedBytes, 0, 0, 0);
            for (int loopIndex = 0; loopIndex < m_nNumLoopsCoverIntro; loopIndex++)
                memcpy((char*)lockedData + m_nLoopLengthBytes * loopIndex, (char*)m_pSampleData + m_nLoopStartOffset, m_nLoopLengthBytes);
            m_pBuffer->Unlock(lockedData, lockedBytes, 0, 0);
            m_bOverwriteIntroWhenWrapped = 0;
        }
        UpdateStatus();
        if (!m_bPaused && !(m_nBufferStatus & DSBSTATUS_PLAYING)) {
            if (m_pBuffer)
                gNumSoundChannelsUsed--;
            if (m_pBuffer)
                m_pBuffer->Release();
            m_pBuffer = 0;
        }
    } else
        m_nBufferStatus = 0;
}

// playing, or paused / about to start
// 0x4fd0c0
bool CAEStaticChannel::IsSoundPlaying() {
    if (!m_pBuffer)
        return false;
    if (!m_bPaused && !m_bShouldPlay)
        return m_nBufferStatus & DSBSTATUS_PLAYING;
    return true;
}

// ms played (-1 when not playing)
// 0x4fd0e0
int CAEStaticChannel::GetPlayTime() {
    if (!IsSoundPlaying())
        return -1;
    return (short)ConvertFromBytesToMS(GetCurrentPosition());
}

// 0x4fd110
int CAEStaticChannel::GetLength() { return (short)ConvertFromBytesToMS(m_nLengthInBytes); }

// fades out and frees the buffer
// 0x4fd120
void CAEStaticChannel::Stop() {
    if (m_pBuffer && (m_nBufferStatus & DSBSTATUS_PLAYING)) {
        if (!gVolumeFader.Fade(m_pBuffer, -100.0f, -1, 1))
            m_pBuffer->Stop();
    }
    if (m_pBuffer)
        gNumSoundChannelsUsed--;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (m_pDirectSound3DBuffer)
        m_pDirectSound3DBuffer->Release();
    m_pDirectSound3DBuffer = 0;
    m_bPaused = 0;
}

// 0x4fd190 target: ??_GCAEStaticChannel@@UAEPAXI@Z
