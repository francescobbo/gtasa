#include "Common.h"
#include "AEAudioUtility.h"
#include "AEAudioPlatform.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "Camera.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AEUserTracks.h"
#include "AudioEngine.h"
#include "AudioZones.h"
// Audio hardware and emitted audio helpers, 0x4e20f2-0x4e4ae0.
// Names follow gta-reversed v1.0 where behavior agrees; layouts are Steam v3.0.
// Includes environment/utility routines, sound setters, loader deleting destructors,
// and collision-audio methods. Keep these emissions together pending firmer object boundaries.
#include <windows.h>
#include "App.h"
#include "AECollision.h"
#include <mmsystem.h>
#include <dsound.h>
#include <objbase.h>
#include <stdlib.h>
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESmoothFadeThread.h"
#include <math.h>
#include <float.h>
#include "Vector.h"
#include "Entity.h"
#include "PlayerPed.h"
#include <string.h>
#include "AEStreamingDecoder.h"
#include "AESound.h"
#include "AEMP3TrackLoader.h"
#include "AEMP3BankLoader.h"
#include "StaticObjects.h"
#include "Timer.h"
#include "Zone.h"
#include "PsGlobal.h"
#include "utils.h"
#include "MenuMgr.h"
// the DirectSound / EAX interface and property set ids (IIDs in .rdata: 0x8a279c, 0x8a8af4, 0x8a8b04)
extern const GUID gIID_IDirectSound3DListener = {0x279afa84, 0x4981, 0x11ce, {0xa5, 0x21, 0x00, 0x20, 0xaf, 0x0b, 0xe5, 0x60}}; // 0x8a279c
extern const GUID gEaxContextPropertySet = {0x1d4870ad, 0x0def, 0x43c0, {0xa4, 0x0c, 0x52, 0x36, 0x32, 0x29, 0x63, 0x42}}; // 0x8a8af4
extern const GUID gEaxFxSlot0PropertySet = {0xc4d79f1e, 0xf1ac, 0x436b, {0xa8, 0x1d, 0xa7, 0x38, 0xe7, 0x04, 0x54, 0x69}}; // 0x8a8b04
int gMissionAudioBanks[290] ={0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 21, 22, 23, 24, 25, 26, 31, 32, 33, 34, 35, 36, 41, 42, 43, 44, 51, 52, 53, 54, 302, 301, 201}; // 0x91bd68
float gAudioDistanceAttenuationTable[1280] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -0.38f, -0.76f, -1.13f, -1.49f, -1.86f, -2.21f, -2.56f, -2.91f, -3.25f, -3.58f, -3.91f, -4.24f, -4.56f, -4.88f, -5.2f, -5.51f, -5.82f, -6.12f, -6.42f, -6.72f, -7.01f, -7.3f, -7.59f, -7.87f, -8.15f, -8.43f, -8.71f, -8.98f, -9.25f, -9.51f, -9.78f, -10.04f, -10.3f, -10.55f, -10.81f, -11.06f, -11.31f, -11.55f, -11.8f, -12.04f, -12.28f, -12.52f, -12.75f, -12.99f, -13.22f, -13.45f, -13.68f, -13.9f, -14.13f, -14.35f, -14.57f, -14.79f, -15.01f, -15.22f, -15.44f, -15.65f, -15.86f, -16.07f, -16.27f, -16.48f, -16.68f, -16.89f, -17.09f, -17.29f, -17.49f, -17.68f, -17.88f, -18.07f, -18.27f, -18.46f, -18.65f, -18.84f, -19.02f, -19.21f, -19.39f, -19.58f, -19.76f, -19.94f, -20.12f, -20.3f, -20.48f, -20.66f, -20.83f, -21.01f, -21.18f, -21.36f, -21.53f, -21.7f, -21.87f, -22.04f, -22.2f, -22.37f, -22.54f, -22.7f, -22.86f, -23.03f, -23.19f, -23.35f, -23.51f, -23.67f, -23.83f, -23.99f, -24.14f, -24.3f, -24.45f, -24.61f, -24.76f, -24.91f, -25.07f, -25.22f, -25.37f, -25.52f, -25.66f, -25.81f, -25.96f, -26.11f, -26.25f, -26.4f, -26.54f, -26.68f, -26.83f, -26.97f, -27.11f, -27.25f, -27.39f, -27.53f, -27.67f, -27.81f, -27.95f, -28.08f, -28.22f, -28.35f, -28.49f, -28.62f, -28.76f, -28.89f, -29.02f, -29.16f, -29.29f, -29.42f, -29.55f, -29.68f, -29.81f, -29.94f, -30.06f, -30.19f, -30.32f, -30.44f, -30.57f, -30.7f, -30.82f, -30.94f, -31.07f, -31.19f, -31.31f, -31.44f, -31.56f, -31.68f, -31.8f, -31.92f, -32.04f, -32.16f, -32.28f, -32.4f, -32.52f, -32.63f, -32.75f, -32.87f, -32.98f, -33.1f, -33.21f, -33.33f, -33.44f, -33.56f, -33.67f, -33.78f, -33.9f, -34.01f, -34.12f, -34.23f, -34.34f, -34.45f, -34.56f, -34.67f, -34.78f, -34.89f, -35.0f, -35.11f, -35.22f, -35.33f, -35.43f, -35.54f, -35.65f, -35.75f, -35.86f, -35.96f, -36.07f, -36.17f, -36.28f, -36.38f, -36.49f, -36.59f, -36.69f, -36.79f, -36.9f, -37.0f, -37.1f, -37.2f, -37.3f, -37.4f, -37.5f, -37.6f, -37.7f, -37.8f, -37.9f, -38.0f, -38.1f, -38.2f, -38.29f, -38.39f, -38.49f, -38.58f, -38.68f, -38.78f, -38.87f, -38.97f, -39.06f, -39.16f, -39.25f, -39.35f, -39.44f, -39.54f, -39.63f, -39.72f, -39.82f, -39.91f, -40.0f, -40.09f, -40.19f, -40.28f, -40.37f, -40.46f, -40.55f, -40.64f, -40.73f, -40.82f, -40.91f, -41.0f, -41.09f, -41.18f, -41.27f, -41.36f, -41.45f, -41.53f, -41.62f, -41.71f, -41.8f, -41.89f, -41.97f, -42.06f, -42.15f, -42.23f, -42.32f, -42.4f, -42.49f, -42.57f, -42.66f, -42.74f, -42.83f, -42.91f, -43.0f, -43.08f, -43.16f, -43.25f, -43.33f, -43.41f, -43.5f, -43.58f, -43.66f, -43.74f, -43.83f, -43.91f, -43.99f, -44.07f, -44.15f, -44.23f, -44.31f, -44.39f, -44.48f, -44.56f, -44.64f, -44.72f, -44.79f, -44.87f, -44.95f, -45.03f, -45.11f, -45.19f, -45.27f, -45.35f, -45.42f, -45.5f, -45.58f, -45.66f, -45.73f, -45.81f, -45.89f, -45.97f, -46.04f, -46.12f, -46.19f, -46.27f, -46.35f, -46.42f, -46.5f, -46.57f, -46.65f, -46.72f, -46.8f, -46.87f, -46.95f, -47.02f, -47.09f, -47.17f, -47.24f, -47.32f, -47.39f, -47.46f, -47.54f, -47.61f, -47.68f, -47.75f, -47.83f, -47.9f, -47.97f, -48.04f, -48.11f, -48.19f, -48.26f, -48.33f, -48.4f, -48.47f, -48.54f, -48.61f, -48.68f, -48.75f, -48.82f, -48.89f, -48.96f, -49.03f, -49.1f, -49.17f, -49.24f, -49.31f, -49.38f, -49.45f, -49.52f, -49.59f, -49.66f, -49.72f, -49.79f, -49.86f, -49.93f, -50.0f, -50.06f, -50.13f, -50.2f, -50.27f, -50.33f, -50.4f, -50.47f, -50.53f, -50.6f, -50.67f, -50.73f, -50.8f, -50.87f, -50.93f, -51.0f, -51.06f, -51.13f, -51.19f, -51.26f, -51.32f, -51.39f, -51.45f, -51.52f, -51.58f, -51.65f, -51.71f, -51.78f, -51.84f, -51.9f, -51.97f, -52.03f, -52.1f, -52.16f, -52.22f, -52.29f, -52.35f, -52.41f, -52.47f, -52.54f, -52.6f, -52.66f, -52.72f, -52.79f, -52.85f, -52.91f, -52.97f, -53.04f, -53.1f, -53.16f, -53.22f, -53.28f, -53.34f, -53.4f, -53.47f, -53.53f, -53.59f, -53.65f, -53.71f, -53.77f, -53.83f, -53.89f, -53.95f, -54.01f, -54.07f, -54.13f, -54.19f, -54.25f, -54.31f, -54.37f, -54.43f, -54.49f, -54.55f, -54.6f, -54.66f, -54.72f, -54.78f, -54.84f, -54.9f, -54.96f, -55.01f, -55.07f, -55.13f, -55.19f, -55.25f, -55.3f, -55.36f, -55.42f, -55.48f, -55.53f, -55.59f, -55.65f, -55.71f, -55.76f, -55.82f, -55.88f, -55.93f, -55.99f, -56.05f, -56.1f, -56.16f, -56.22f, -56.27f, -56.33f, -56.38f, -56.44f, -56.5f, -56.55f, -56.61f, -56.66f, -56.72f, -56.77f, -56.83f, -56.88f, -56.94f, -56.99f, -57.05f, -57.1f, -57.16f, -57.21f, -57.27f, -57.32f, -57.38f, -57.43f, -57.48f, -57.54f, -57.59f, -57.65f, -57.7f, -57.75f, -57.81f, -57.86f, -57.91f, -57.97f, -58.02f, -58.07f, -58.13f, -58.18f, -58.23f, -58.29f, -58.34f, -58.39f, -58.45f, -58.5f, -58.55f, -58.6f, -58.66f, -58.71f, -58.76f, -58.81f, -58.86f, -58.92f, -58.97f, -59.02f, -59.07f, -59.12f, -59.17f, -59.23f, -59.28f, -59.33f, -59.38f, -59.43f, -59.48f, -59.53f, -59.58f, -59.63f, -59.69f, -59.74f, -59.79f, -59.84f, -59.89f, -59.94f, -59.99f, -60.04f, -60.09f, -60.14f, -60.19f, -60.24f, -60.29f, -60.34f, -60.39f, -60.44f, -60.49f, -60.54f, -60.59f, -60.64f, -60.69f, -60.74f, -60.78f, -60.83f, -60.88f, -60.93f, -60.98f, -61.03f, -61.08f, -61.13f, -61.18f, -61.22f, -61.27f, -61.32f, -61.37f, -61.42f, -61.47f, -61.51f, -61.56f, -61.61f, -61.66f, -61.71f, -61.75f, -61.8f, -61.85f, -61.9f, -61.94f, -61.99f, -62.04f, -62.09f, -62.13f, -62.18f, -62.23f, -62.28f, -62.32f, -62.37f, -62.42f, -62.46f, -62.51f, -62.56f, -62.6f, -62.65f, -62.7f, -62.74f, -62.79f, -62.84f, -62.88f, -62.93f, -62.97f, -63.02f, -63.07f, -63.11f, -63.16f, -63.2f, -63.25f, -63.3f, -63.34f, -63.39f, -63.43f, -63.48f, -63.52f, -63.57f, -63.61f, -63.66f, -63.71f, -63.75f, -63.8f, -63.84f, -63.89f, -63.93f, -63.98f, -64.02f, -64.06f, -64.11f, -64.15f, -64.2f, -64.24f, -64.29f, -64.33f, -64.38f, -64.42f, -64.46f, -64.51f, -64.55f, -64.6f, -64.64f, -64.69f, -64.73f, -64.77f, -64.82f, -64.86f, -64.9f, -64.95f, -64.99f, -65.03f, -65.08f, -65.12f, -65.17f, -65.21f, -65.25f, -65.29f, -65.34f, -65.38f, -65.42f, -65.47f, -65.51f, -65.55f, -65.6f, -65.64f, -65.68f, -65.72f, -65.77f, -65.81f, -65.85f, -65.89f, -65.94f, -65.98f, -66.02f, -66.06f, -66.11f, -66.15f, -66.19f, -66.23f, -66.27f, -66.32f, -66.36f, -66.4f, -66.44f, -66.48f, -66.52f, -66.57f, -66.61f, -66.65f, -66.69f, -66.73f, -66.77f, -66.82f, -66.86f, -66.9f, -66.94f, -66.98f, -67.02f, -67.06f, -67.1f, -67.14f, -67.19f, -67.23f, -67.27f, -67.31f, -67.35f, -67.39f, -67.43f, -67.47f, -67.51f, -67.55f, -67.59f, -67.63f, -67.67f, -67.71f, -67.75f, -67.79f, -67.83f, -67.87f, -67.91f, -67.95f, -67.99f, -68.03f, -68.07f, -68.11f, -68.15f, -68.19f, -68.23f, -68.27f, -68.31f, -68.35f, -68.39f, -68.43f, -68.47f, -68.51f, -68.55f, -68.59f, -68.63f, -68.67f, -68.71f, -68.75f, -68.79f, -68.82f, -68.86f, -68.9f, -68.94f, -68.98f, -69.02f, -69.06f, -69.1f, -69.14f, -69.17f, -69.21f, -69.25f, -69.29f, -69.33f, -69.37f, -69.41f, -69.44f, -69.48f, -69.52f, -69.56f, -69.6f, -69.64f, -69.67f, -69.71f, -69.75f, -69.79f, -69.83f, -69.86f, -69.9f, -69.94f, -69.98f, -70.01f, -70.05f, -70.09f, -70.13f, -70.17f, -70.2f, -70.24f, -70.28f, -70.32f, -70.35f, -70.39f, -70.43f, -70.47f, -70.5f, -70.54f, -70.58f, -70.61f, -70.65f, -70.69f, -70.73f, -70.76f, -70.8f, -70.84f, -70.87f, -70.91f, -70.95f, -70.98f, -71.02f, -71.06f, -71.09f, -71.13f, -71.17f, -71.2f, -71.24f, -71.28f, -71.31f, -71.35f, -71.39f, -71.42f, -71.46f, -71.49f, -71.53f, -71.57f, -71.6f, -71.64f, -71.68f, -71.71f, -71.75f, -71.78f, -71.82f, -71.86f, -71.89f, -71.93f, -71.96f, -72.0f, -72.03f, -72.07f, -72.11f, -72.14f, -72.18f, -72.21f, -72.25f, -72.28f, -72.32f, -72.35f, -72.39f, -72.42f, -72.46f, -72.5f, -72.53f, -72.57f, -72.6f, -72.64f, -72.67f, -72.71f, -72.74f, -72.78f, -72.81f, -72.85f, -72.88f, -72.92f, -72.95f, -72.99f, -73.02f, -73.05f, -73.09f, -73.12f, -73.16f, -73.19f, -73.23f, -73.26f, -73.3f, -73.33f, -73.37f, -73.4f, -73.43f, -73.47f, -73.5f, -73.54f, -73.57f, -73.61f, -73.64f, -73.67f, -73.71f, -73.74f, -73.78f, -73.81f, -73.84f, -73.88f, -73.91f, -73.95f, -73.98f, -74.01f, -74.05f, -74.08f, -74.11f, -74.15f, -74.18f, -74.22f, -74.25f, -74.28f, -74.32f, -74.35f, -74.38f, -74.42f, -74.45f, -74.48f, -74.52f, -74.55f, -74.58f, -74.62f, -74.65f, -74.68f, -74.72f, -74.75f, -74.78f, -74.82f, -74.85f, -74.88f, -74.91f, -74.95f, -74.98f, -75.01f, -75.05f, -75.08f, -75.11f, -75.14f, -75.18f, -75.21f, -75.24f, -75.28f, -75.31f, -75.34f, -75.37f, -75.41f, -75.44f, -75.47f, -75.5f, -75.54f, -75.57f, -75.6f, -75.63f, -75.67f, -75.7f, -75.73f, -75.76f, -75.79f, -75.83f, -75.86f, -75.89f, -75.92f, -75.95f, -75.99f, -76.02f, -76.05f, -76.08f, -76.11f, -76.15f, -76.18f, -76.21f, -76.24f, -76.27f, -76.31f, -76.34f, -76.37f, -76.4f, -76.43f, -76.46f, -76.5f, -76.53f, -76.56f, -76.59f, -76.62f, -76.65f, -76.68f, -76.72f, -76.75f, -76.78f, -76.81f, -76.84f, -76.87f, -76.9f, -76.93f, -76.97f, -77.0f, -77.03f, -77.06f, -77.09f, -77.12f, -77.15f, -77.18f, -77.21f, -77.24f, -77.28f, -77.31f, -77.34f, -77.37f, -77.4f, -77.43f, -77.46f, -77.49f, -77.52f, -77.55f, -77.58f, -77.61f, -77.64f, -77.68f, -77.71f, -77.74f, -77.77f, -77.8f, -77.83f, -77.86f, -77.89f, -77.92f, -77.95f, -77.98f, -78.01f, -78.04f, -78.07f, -78.1f, -78.13f, -78.16f, -78.19f, -78.22f, -78.25f, -78.28f, -78.31f, -78.34f, -78.37f, -78.4f, -78.43f, -78.46f, -78.49f, -78.52f, -78.55f, -78.58f, -78.61f, -78.64f, -78.67f, -78.7f, -78.73f, -78.76f, -78.79f, -78.82f, -78.85f, -78.88f, -78.91f, -78.94f, -78.97f, -79.0f, -79.03f, -79.05f, -79.08f, -79.11f, -79.14f, -79.17f, -79.2f, -79.23f, -79.26f, -79.29f, -79.32f, -79.35f, -79.38f, -79.41f, -79.44f, -79.46f, -79.49f, -79.52f, -79.55f, -79.58f, -79.61f, -79.64f, -79.67f, -79.7f, -79.73f, -79.75f, -79.78f, -79.81f, -79.84f, -79.87f, -79.9f, -79.93f, -79.96f, -79.98f, -80.01f, -80.04f, -80.07f, -80.1f, -80.13f, -80.16f, -80.18f, -80.21f, -80.24f, -80.27f, -80.3f, -80.33f, -80.36f, -80.38f, -80.41f, -80.44f, -80.47f, -80.5f, -80.53f, -80.55f, -80.58f, -80.61f, -80.64f, -80.67f, -80.7f, -80.72f, -80.75f, -80.78f, -80.81f, -80.84f, -80.86f, -80.89f, -80.92f, -80.95f, -80.98f, -81.0f, -81.03f, -81.06f, -81.09f, -81.12f, -81.14f, -81.17f, -81.2f, -81.23f, -81.25f, -81.28f, -81.31f, -81.34f, -81.36f, -81.39f, -81.42f, -81.45f, -81.48f, -81.5f, -81.53f, -81.56f, -81.59f, -81.61f, -81.64f, -81.67f, -81.7f, -81.72f, -81.75f, -81.78f, -81.8f, -81.83f, -81.86f, -81.89f, -81.91f, -81.94f, -81.97f, -82.0f, -82.02f, -82.05f, -82.08f, -82.1f, -82.13f, -82.16f, -82.19f, -82.21f, -82.24f, -82.27f, -82.29f, -82.32f, -82.35f, -82.37f, -82.4f, -82.43f, -82.45f, -82.48f, -82.51f, -82.54f, -82.56f, -82.59f, -82.62f, -82.64f, -82.67f, -82.7f, -82.72f, -82.75f, -82.78f, -82.8f, -82.83f, -82.86f, -82.88f, -82.91f, -82.93f, -82.96f, -82.99f, -83.01f, -83.04f, -83.07f, -83.09f, -83.12f, -83.15f, -83.17f, -83.2f, -83.23f, -83.25f, -83.28f, -83.3f, -83.33f, -83.36f, -83.38f, -83.41f, -83.44f, -83.46f, -83.49f, -83.51f, -83.54f, -83.57f, -83.59f, -83.62f, -83.64f, -83.67f, -83.7f, -83.72f, -83.75f, -83.77f, -83.8f, -83.83f, -83.85f, -83.88f, -83.9f, -83.93f, -83.95f, -83.98f, -84.01f, -84.03f, -84.06f, -84.08f, -84.11f, -84.13f, -84.16f, -84.19f, -84.21f, -84.24f, -84.26f, -84.29f}; // 0x91c350
LARGE_INTEGER gAudioPerformanceFrequency; // 0xbd8798
float gAudioHardwareInitScaleBase = 0.0004f; // 0x91c214
float gDirectionalMikeFrontLimit = 0.707f; // 0x91c338
float gDirectionalMikeRearLimit = -0.707f; // 0x91c33c
float gDirectionalMikeMaxAttenuation = -6.0f; // 0x91c340
float gListenerMaxForwardOffset = 0.5f; // 0x91c344
float gListenerMinPlayerDistance = 0.5f; // 0x91c348
float gListenerRearOffset = 2.0f; // 0x91c34c
tAudioZoneReverb gAudioZoneReverbTable[68] = { // 0x91d750 (environment, depth) by audio zone
    {23, {0, 0, 0}, -100}, {19, {0, 0, 0}, -100}, {15, {0, 0, 0}, -100}, {16, {0, 0, 0}, -100},
    {4, {0, 0, 0}, -12}, {23, {0, 0, 0}, -100}, {4, {0, 0, 0}, -12}, {23, {0, 0, 0}, -100},
    {10, {0, 0, 0}, -30}, {23, {0, 0, 0}, -100}, {23, {0, 0, 0}, -100}, {23, {0, 0, 0}, -100},
    {23, {0, 0, 0}, -100}, {23, {0, 0, 0}, -100}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12},
    {4, {0, 0, 0}, -12}, {5, {0, 0, 0}, -30}, {2, {0, 0, 0}, -20}, {10, {0, 0, 0}, -30},
    {10, {0, 0, 0}, -30}, {4, {0, 0, 0}, -12}, {2, {0, 0, 0}, -20}, {10, {0, 0, 0}, -30},
    {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {2, {0, 0, 0}, -20},
    {2, {0, 0, 0}, -20}, {5, {0, 0, 0}, -30}, {4, {0, 0, 0}, -12}, {23, {0, 0, 0}, -100},
    {4, {0, 0, 0}, -12}, {5, {0, 0, 0}, -30}, {2, {0, 0, 0}, -20}, {4, {0, 0, 0}, -12},
    {1, {0, 0, 0}, -12}, {2, {0, 0, 0}, -20}, {23, {0, 0, 0}, -100}, {2, {0, 0, 0}, -20},
    {4, {0, 0, 0}, -12}, {9, {0, 0, 0}, -20}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12},
    {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12},
    {5, {0, 0, 0}, -20}, {2, {0, 0, 0}, -20}, {10, {0, 0, 0}, -30}, {23, {0, 0, 0}, -100},
    {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12},
    {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12},
    {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12},
    {4, {0, 0, 0}, -12}, {4, {0, 0, 0}, -12}, {2, {0, 0, 0}, -20}, {4, {0, 0, 0}, -12},
};
float gCollisionAudioInitScaleBase = 0.0004f; // 0x91d97c
class CAEMP3BankLoader;
class CAEMP3TrackLoader;

// 0x4e2100
void CAEAudioEntity::UpdateParameters(CAESound* sound, short playPosition) {}

// a doppler factor for a source moving from distance d0 to d1 between two times (ms), 1 when off
// 0x4e2110
float GetDopplerRelativeFrequency(float previousDistance, float currentDistance, unsigned previousTime, unsigned currentTime, float dopplerScale) {
    float distanceDelta = currentDistance - previousDistance;
    if (gCamera.Get_Just_Switched_Status() || dopplerScale == 0.0f || distanceDelta == 0.0f || currentTime <= previousTime)
        return 1.0f;
    float relativeSpeed = distanceDelta * 1000.0f / (float)(currentTime - previousTime) * dopplerScale;
    if (fabsf(relativeSpeed) >= 340.0f)
        return 1.0f;
    if (relativeSpeed < 0.0f) {
        if (relativeSpeed < -35.0)
            relativeSpeed = -35.0f;
        return (float)(340.0 / (relativeSpeed + 340.0));
    }
    if (35.0 < relativeSpeed)
        relativeSpeed = 35.0f;
    return (float)(340.0 / (relativeSpeed + 340.0));
}

// 0x4e2220
float GetDistanceAttenuation(float distance) {
    float attenuation;
    if (distance >= 128.0f)
        attenuation = -100.0f;
    else {
        float index = (float)floor((float)(distance * 10.0));
        attenuation = gAudioDistanceAttenuationTable[(int)index];
    }
    return attenuation;
}

// the attenuation for a direction (normalised): 0 in front, down to 0x91c340 dB behind
// 0x4e2280
float GetDirectionalMikeAttenuation(CVector* direction) {
    CVector normalisedDirection = *direction;
    normalisedDirection.Normalise();
    float forwardComponent = normalisedDirection.x * 0.0f + normalisedDirection.y + normalisedDirection.z * 0.0f;
    if (gDirectionalMikeFrontLimit == -1.0f || forwardComponent >= gDirectionalMikeFrontLimit)
        return 0.0f;
    if (gDirectionalMikeRearLimit < forwardComponent)
        return (gDirectionalMikeFrontLimit - forwardComponent) / (gDirectionalMikeFrontLimit - gDirectionalMikeRearLimit) * gDirectionalMikeMaxAttenuation;
    return gDirectionalMikeMaxAttenuation;
}

// Current reverb environment/depth: 0x17 / -100 while paused, 0x16 / -12 underwater.
// 0x4e2320
void GetReverbEnvironmentAndDepth(char* environment, int* depth) {
    short audioZone;
    if (gUserPause || gCodePause) {
        *environment = 0x17;
        *depth = -100;
        return;
    }
    if (gUnderWaterness > 0.5f) {
        *environment = 0x16;
        *depth = -12;
        return;
    }
    if (gNumActiveAudioSpheres <= 0) {
        if (gNumActiveAudioBoxes <= 0)
            goto none;
        audioZone = gAudioBoxes_bfb110[gActiveAudioBoxIndices[0]].m_nAudioZone;
    } else
        audioZone = gAudioSpheres_bfbfe0[gActiveAudioSphereIndices[0]].m_nAudioZone;
    if (audioZone != -1)
        goto found;
none:
    if (gCurrArea == 0) {
        *environment = 0x17;
        *depth = -100;
        return;
    }
    audioZone = 0xe;
found:
    *environment = gAudioZoneReverbTable[audioZone].environment;
    *depth = gAudioZoneReverbTable[audioZone].depth;
}

// the point p in listener space (x right, y forward, z up): the listener sits behind the camera
// (0x91c34c) in modes 7, 8 and 16, else up to 0.5 m ahead of it towards the player
// 0x4e2400
void GetPositionRelativeToCamera(CVector* relativePosition, CVector* worldPosition) {
    CMatrix cameraMatrix;
    cameraMatrix.m_attached = 0;
    cameraMatrix.m_ownsAttached = 0;
    if (worldPosition) {
        int cameraMode = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
        CPlaceable* camera = &gCamera;
        CVector cameraOffset;
        if (cameraMode < 7 || (cameraMode > 8 && cameraMode != 0x10)) {
            CPlayerPed* player = FindPlayerPed(-1);
            float playerDistance = gListenerMinPlayerDistance;
            if (player) {
                CVector* cameraPosition = camera->m_matrix ? &camera->m_matrix->pos : (CVector*)&camera->m_placement;
                CVector* playerPosition = player->m_matrix ? &player->m_matrix->pos : (CVector*)&player->m_placement;
                float dx = playerPosition->x - cameraPosition->x, dy = playerPosition->y - cameraPosition->y, dz = playerPosition->z - cameraPosition->z;
                playerDistance = sqrtf(dx * dx + dy * dy + dz * dz);
            }
            float forwardDistance = playerDistance - gListenerMinPlayerDistance;
            float forwardOffset = gListenerMaxForwardOffset <= forwardDistance ? gListenerMaxForwardOffset : forwardDistance;
            if (!(0.0f <= forwardOffset))
                forwardOffset = 0.0f;
            else
                forwardOffset = gListenerMaxForwardOffset <= forwardDistance ? gListenerMaxForwardOffset : forwardDistance;
            cameraMatrix = gCamera.field_974;
            CVector* cameraPosition = camera->m_matrix ? &camera->m_matrix->pos : (CVector*)&camera->m_placement;
            cameraOffset.x = worldPosition->x - (cameraPosition->x + forwardOffset * cameraMatrix.up.x);
            cameraOffset.y = worldPosition->y - (cameraPosition->y + cameraMatrix.up.y * forwardOffset);
            cameraOffset.z = worldPosition->z - (cameraPosition->z + cameraMatrix.up.z * forwardOffset);
        } else {
            cameraMatrix = gCamera.field_974;
            CVector* cameraPosition = camera->m_matrix ? &camera->m_matrix->pos : (CVector*)&camera->m_placement;
            cameraOffset.x = worldPosition->x - (cameraPosition->x - gListenerRearOffset * cameraMatrix.up.x);
            cameraOffset.y = worldPosition->y - (cameraPosition->y - cameraMatrix.up.y * gListenerRearOffset);
            cameraOffset.z = worldPosition->z - (cameraPosition->z - cameraMatrix.up.z * gListenerRearOffset);
        }
        relativePosition->x = -(cameraOffset.x * cameraMatrix.right.x + cameraOffset.y * cameraMatrix.right.y + cameraOffset.z * cameraMatrix.right.z);
        relativePosition->y = cameraMatrix.up.z * cameraOffset.z + cameraOffset.y * cameraMatrix.up.y + cameraOffset.x * cameraMatrix.up.x;
        relativePosition->z = cameraMatrix.at.y * cameraOffset.y + cameraMatrix.at.x * cameraOffset.x + cameraMatrix.at.z * cameraOffset.z;
    }
    // cameraMatrix is a real CMatrix; its scope exit invokes the destructor.
}

// 0x4e26d0
void GetEntityPositionRelativeToCamera(CVector* out, CEntity* e) {
    CVector* p;
    if (e->m_matrix)
        p = &e->m_matrix->pos;
    else
        p = (CVector*)&e->m_placement;
    GetPositionRelativeToCamera(out, p);
}

// 0x4e2710
void CAEAudioChannel::SetFlags(int flags) { m_nFlags = flags; }

// Header helpers emitted in this object.
// 0x4e2720 target: ?IsStreamingFromDVD@CAETrackLoader@@QAEDXZ
// 0x4e2730 target: ?GetDVDDriveLetter@CAETrackLoader@@QAEEXZ
// 0x4e2740 target: ?GetTrackHeader@CAEStreamingChannel@@QAEPAXXZ
// 0x4e2760 target: ??1CAEAudioHardware@@QAE@XZ

// 0x4e2770
void CUserTracks::ResetScanState() {
    if (m_scanState >= 2 && m_scanState <= 3)
        m_scanState = 0;
}

// 0x4e2790
void CAESmoothFadeThread::SetNumAvailableBuffers(int count) { m_nNumAvailableBuffers = count; }

// 0x4e1ad0
unsigned char CAEAudioHardware::EaxSupportLevel() {
    return m_n3dEffectsQueryResult;
}

// ---- EAX probe on a small 3D buffer: +0xda8 = 1 when the EAX property sets work, else 2.
// 0x4e27a0
CAEAudioHardware::CAEAudioHardware() {
    for (int i = 0; i < 64; i++) {
        m_aNumChannelsInSlot[i] = 0;
        m_aChannelVolumes[i] = -1000.0f;
        m_aChannelFlags[i] = 0;
        m_aChannelFrequencyScalingFactors[i] = 1.0f;
    }
    for (int i = 0; i < 300; i++) {
        m_aVirtualChannelBankSlots[i] = -1;
        m_aVirtualChannelSoundIds[i] = -1;
    }
    m_nNumAvailableChannels = 0;
    m_fMusicMasterScalingFactor = 1.0f;
    m_fEffectsMasterScalingFactor = 1.0f;
    m_fMusicFaderScalingFactor = 1.0f;
    m_fEffectsFaderScalingFactor = 1.0f;
    m_n3dEffectsQueryResult = 0;
    m_fNonStreamFaderScalingFactor = 1.0f;
    m_nReverbEnvironment = (char)0xff;
    m_fStreamFaderScalingFactor = 1.0f;
    m_nReverbDepth = -10000;
    // Matching: the original clears these adjacent bytes with one word store.
    *(short*)&m_bInitialised = 0;
}

// 0x4e2860
void CAEAudioHardware::Query3DSoundEffects() {
    IDirectSound8* ds = m_pDirectSound;
    WAVEFORMATEX wf;
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = 1;
    wf.nSamplesPerSec = 44100;
    wf.nAvgBytesPerSec = 88200;
    wf.nBlockAlign = 2;
    wf.wBitsPerSample = 16;
    wf.cbSize = 0;
    DSBUFFERDESC desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_CTRL3D;
    desc.dwBufferBytes = 0x400;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &wf;
    desc.guid3DAlgorithm = gGuidNull;
    IDirectSoundBuffer* buf;
    IDirectSound3DBuffer* buffer3D;
    IKsPropertySet* ks;
    if (FAILED(ds->CreateSoundBuffer(&desc, &buf, 0)))
        return;
    if (FAILED(buf->QueryInterface(gIID_IDirectSound3DBuffer, (void**)&buffer3D)))
        return;
    if (buf) {
        if (!buffer3D)
            goto release_buf;
        if (buffer3D->QueryInterface(gIID_IKsPropertySet, (void**)&ks) == S_OK) {
            GUID g = gEaxFxSlot0PropertySet;
            DWORD two = 2;
            LONG room = -1000;
            if (SUCCEEDED(ks->Set(gEaxContextPropertySet, 2, 0, 0, &g, 0x10)) &&
                SUCCEEDED(ks->Set(gEaxFxSlot0PropertySet, 2, 0, 0, &two, 4)) &&
                SUCCEEDED(ks->Set(gEaxFxSlot0PropertySet, 5, 0, 0, &room, 4)))
                m_n3dEffectsQueryResult = 1;
            if (ks)
                ks->Release();
        }
        if (!m_n3dEffectsQueryResult)
            m_n3dEffectsQueryResult = 2;
    }
release_buf:
    SAFE_RELEASE(buffer3D);
    if (buf)
        buf->Release();
}

// Fetch the bank-slot sample, prepare its static channel, and start at a time or percentage offset.
// 0x4e2a90
void CAEAudioHardware::PlaySound(short channel, unsigned short channelSlot, int soundId, int bankSlot, short playPosition, unsigned flags, float speed) {
    int channelInt = channel;
    int bufferSize, bankSlotCopy = bankSlot;
    void* buffer;
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channelInt])
        return;
    // Matching: retain the original four-byte local; the loader writes its low word.
    int sampleRate = bankSlot;
    buffer = m_pMP3BankLoader->GetSoundBuffer(soundId, bankSlot, &bufferSize, (short*)&sampleRate);
    if (!buffer)
        return;
    int loopOffset = m_pMP3BankLoader->GetLoopOffset(soundId, bankSlotCopy);
    unsigned short channelIndex = (unsigned short)(channel + channelSlot);
    if (channelIndex >= 0x40)
        return;
    CAEAudioChannel** audioChannel = m_aChannels + channelIndex;
    if (!((CAEStaticChannel*)*audioChannel)->SetAudioBuffer(buffer, bufferSize, soundId, bankSlotCopy, loopOffset, sampleRate))
        return;
    short startPosition = playPosition;
    if (startPosition < 0)
        startPosition = 0;
    int length = (*audioChannel)->GetLength();
    if ((flags & 8) && startPosition > 0)
        startPosition = (short)(int)floor((float)((float)startPosition / 100.0 * (float)length));
    if (length < startPosition)
        startPosition = (short)length;
    if (m_n3dEffectsQueryResult)
        (*audioChannel)->SetNotInRoom(!(flags & 0x200));
    (*audioChannel)->Play(startPosition, flags, speed);
    m_aChannelFlags[channelSlot + channel] = (short)flags;
    (*audioChannel)->m_nFlags = (short)flags;
}

// 0x4e2bf0
short CAEAudioHardware::GetNumAvailableChannels() { return m_nNumAvailableChannels; }

// 0x4e2c00
void CAEAudioHardware::GetChannelPlayTimes(short channel, short* playTimes) {
    unsigned firstChannel = channel;
    unsigned numChannels = m_aNumChannelsInSlot[firstChannel];
    if (!playTimes)
        return;
    // The guard repeats the loop test and `out` is a copy of playTimes made inside it: needed to match.
    // The copy is referenced in the loop preheader, so its register priority beats the strength-reduced
    // channel pointer's (esi for out, edi for the pointer), and the repeated test keeps the numChannels load
    // above the null check.
    if (firstChannel < numChannels - 1 + firstChannel) {
        short* out = playTimes;
        for (unsigned i = firstChannel; i < numChannels - 1 + firstChannel; i++)
            *out++ = (short)m_aChannels[i]->GetPlayTime();
    }
}

// 0x4e2c50
void CAEAudioHardware::SetChannelVolume(short channel, unsigned short channelSlot, float volume, int unused) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    if (!_finite(volume))
        volume = -100.0f;
    m_aChannelVolumes[channelSlot + channel] = volume;
}

// 0x4e2cb0 target: ?LoadSoundBank@CAEAudioHardware@@QAEXGF@Z
__declspec(noinline) void CAEAudioHardware::LoadSoundBank(unsigned short bank, short bankSlot) {
    if (!m_bDisableEffectsLoading) {
        m_pMP3BankLoader->LoadSoundBank(bank, bankSlot);
        return;
    }
}

// 0x4e2cd0 target: ?IsSoundBankLoaded@CAEAudioHardware@@QAE_NGF@Z
__declspec(noinline) bool CAEAudioHardware::IsSoundBankLoaded(unsigned short bank, short bankSlot) { return m_pMP3BankLoader->IsSoundBankLoaded(bank, bankSlot); }

// 0x4e2ce0
bool CAEAudioHardware::GetSoundBankLoadingStatus(int bank, int bankSlot) { return m_pMP3BankLoader->GetSoundBankLoadingStatus(bank, bankSlot); }

// 0x4e2cf0
void CAEAudioHardware::StopSound(short channel, unsigned short channelSlot) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    if (m_aChannels[channelSlot + channel]) {
        CAEAudioChannel** audioChannel = &m_aChannels[channelSlot + channel];
        (*audioChannel)->Stop();
    }
}

// 0x4e2d30
void CAEAudioHardware::SetChannelPosition(short channel, unsigned short channelSlot, CVector* position, int unused) {
    if (channel < 0 || channelSlot >= m_aNumChannelsInSlot[channel])
        return;
    CAEAudioChannel* audioChannel = m_aChannels[channelSlot + channel];
    if (audioChannel)
        audioChannel->SetPosition(position);
}

// 0x4e2d70
void CAEAudioHardware::SetChannelFrequencyScalingFactor(short channel, unsigned short channelSlot, float value) {
    if (channel < 0)
        return;
    if (channelSlot < m_aNumChannelsInSlot[channel])
        m_aChannelFrequencyScalingFactors[channelSlot + channel] = value;
}

__declspec(noinline) float AudioLog10(float x); // 0x4e44b0
// the channel volumes for this frame: per bank class (flag 1) the loudest playing channel sets the
// headroom (decaying by 1.2 dB, or 0.5 dB after a flag-0x80 peak, per frame), linear gains scaled down
// when their sum would clip 16383, then the master/class gains (+0x410..+0x424) and the speeds
// 0x4e2da0
void CAEAudioHardware::RescaleChannelVolumes() {
    unsigned short* flags = (unsigned short*)m_aChannelFlags;
    float* volumes = m_aChannelVolumes;
    float* gains = m_aChannelGains;
    float* frequencyScalingFactors = m_aChannelFrequencyScalingFactors;
    CAEAudioChannel** channels = m_aChannels;
    float maxGlobalVolume = 0.0f, maxSecondaryVolume = 0.0f, duckableGainSum = 0.0f, unduckableGainSum = 0.0f;
    unsigned char globalSlowFadeout = 0, secondarySlowFadeout = 0;
    int i;
    for (i = 0; i < (unsigned short)m_nNumChannels; i++) {
        if (!channels[i] || channels[i]->GetPlayTime() == -1)
            volumes[i] = -100.0f;
        else {
            if (maxGlobalVolume < volumes[i]) {
                maxGlobalVolume = volumes[i];
                globalSlowFadeout = (unsigned char)(((int)(short)flags[i] >> 7) & 1);
            }
            if ((flags[i] & 1) && maxSecondaryVolume < volumes[i]) {
                maxSecondaryVolume = volumes[i];
                secondarySlowFadeout = (unsigned char)((flags[i] >> 7) & 1);
            }
        }
    }
    float* previousGlobalVolume = &m_fPrevMaxGlobalVolume;
    float* previousSecondaryVolume = &m_fPrevMaxSecondaryVolume;
    if (maxGlobalVolume < *previousGlobalVolume) {
        if (!m_bPrevGlobalSlowFadeout) {
            float f = (float)(*previousGlobalVolume - 1.2000000476837158);
            if (maxGlobalVolume < f)
                maxGlobalVolume = f;
        } else {
            float f = (float)(*previousGlobalVolume - 0.5);
            if (maxGlobalVolume < f) {
                globalSlowFadeout = 1;
                maxGlobalVolume = f;
            }
        }
    }
    if (maxSecondaryVolume < *previousSecondaryVolume) {
        if (!m_bPrevSecondarySlowFadeout) {
            float f = (float)(*previousSecondaryVolume - 1.2000000476837158);
            if (maxSecondaryVolume < f)
                maxSecondaryVolume = f;
        } else {
            float f = (float)(*previousSecondaryVolume - 0.5);
            if (maxSecondaryVolume < f) {
                secondarySlowFadeout = 1;
                maxSecondaryVolume = f;
            }
        }
    }
    for (i = 0; i < (unsigned short)m_nNumChannels; i++) {
        float v = 0.0f;
        if (!(flags[i] & 4))
            v = (flags[i] & 1) ? volumes[i] - maxSecondaryVolume : volumes[i] - maxGlobalVolume;
        else if (volumes[i] < 0.0f)
            v = volumes[i];
        volumes[i] = v;
        float g = powf(10.0f, (float)(volumes[i] / 20.0));
        gains[i] = g;
        if (!(flags[i] & 2)) {
            int t;
            if (!(flags[i] & 0x40) || !channels[i] || (t = channels[i]->GetPlayTime()) < 0)
                duckableGainSum = duckableGainSum + gains[i];
            else {
                short len = (short)channels[i]->GetLength();
                int pt = channels[i]->GetPlayTime();
                float f = (float)(len - pt) * gains[i] / (float)(int)len;
                if (0.0f <= f) {
                    if (gains[i] < f)
                        f = gains[i];
                    duckableGainSum = f + duckableGainSum;
                } else
                    duckableGainSum = duckableGainSum + 0.0f;
            }
        } else
            unduckableGainSum = g + unduckableGainSum;
    }
    float duckingScale = 0.0f;
    *previousSecondaryVolume = maxSecondaryVolume;
    m_bPrevGlobalSlowFadeout = globalSlowFadeout;
    *previousGlobalVolume = maxGlobalVolume;
    m_bPrevSecondarySlowFadeout = secondarySlowFadeout;
    float maxAmplitude = 16383.0f;
    if (duckableGainSum != 0.0f)
        duckingScale = (float)((6.400000095367432 - unduckableGainSum * 0.800000011920929) * maxAmplitude) / duckableGainSum;
    if (maxAmplitude < duckingScale)
        duckingScale = 16383.0f;
    for (i = 0; i < (unsigned short)m_nNumChannels; i++) {
        float k = (flags[i] & 2) ? maxAmplitude : duckingScale;
        gains[i] = gains[i] * k;
        float masterScale = (flags[i] & 0x10) ? m_fMusicFaderScalingFactor * m_fMusicMasterScalingFactor
                                              : m_fEffectsFaderScalingFactor * m_fEffectsMasterScalingFactor;
        gains[i] = masterScale * gains[i];
        float groupScale = (flags[i] & 0x20) ? m_fNonStreamFaderScalingFactor : m_fStreamFaderScalingFactor;
        gains[i] = groupScale * gains[i];
        if (gains[i] == 0.0f) {
            if (channels[i])
                channels[i]->SetVolume(-100.0f);
        } else if (channels[i])
            channels[i]->SetVolume((float)(AudioLog10(gains[i] / maxAmplitude) * 20.0));
        if (channels[i])
            channels[i]->SetFrequencyScalingFactor(frequencyScalingFactors[i]);
        maxAmplitude = 16383.0f;
    }
}

// 0x4e3210
void CAEAudioHardware::UpdateReverbEnvironment() {
    char environment;
    int depth;
    GetReverbEnvironmentAndDepth(&environment, &depth);
    if (environment == m_nReverbEnvironment && depth == m_nReverbDepth)
        return;
    int channelIndex = 0;
    CAEAudioChannel** channel;
    // the channel pointer is set inside the loop: hoisting it above the count test changes the registers
    for (; channelIndex < (unsigned short)m_nNumChannels; channelIndex++) {
        channel = m_aChannels + channelIndex;
        if (*channel && (*channel)->SetReverbAndDepth(environment, depth)) {
            m_nReverbEnvironment = environment;
            m_nReverbDepth = depth;
            return;
        }
    }
}

// 0x4e32a0
float CAEAudioHardware::GetSoundHeadroom(int soundId, int bankSlot) { return m_pMP3BankLoader->GetSoundHeadroom(soundId, bankSlot); }

// 0x4e32b0
void CAEAudioHardware::EnableEffectsLoading() { m_bDisableEffectsLoading = 0; }

// 0x4e32c0
void CAEAudioHardware::DisableEffectsLoading() { m_bDisableEffectsLoading = 1; }

// 0x4e32d0
void CAEAudioHardware::RequestVirtualChannelSoundInfo(unsigned short virtualChannel, short soundId, short bankSlot) {
    if (virtualChannel < 300) {
        m_aVirtualChannelBankSlots[virtualChannel] = bankSlot;
        m_aVirtualChannelSoundIds[virtualChannel] = soundId;
        return;
    }
}

// 0x4e3300
void CAEAudioHardware::GetVirtualChannelSoundLengths(void* out) { memcpy(out, m_aVirtualChannelSoundLengths, 0x96 * 4); }

// 0x4e3320
void CAEAudioHardware::GetVirtualChannelSoundLoopStartTimes(void* out) { memcpy(out, m_aVirtualChannelLoopTimes, 0x96 * 4); }

// 0x4e3340
void CAEAudioHardware::LoadSound(int bank, int soundId, int bankSlot) {
    if (!m_bDisableEffectsLoading) {
        m_pMP3BankLoader->LoadSound(bank, soundId, bankSlot);
        return;
    }
}

// 0x4e3360
bool CAEAudioHardware::IsSoundLoaded(int bank, int soundId, int bankSlot) { return m_pMP3BankLoader->IsSoundLoaded(bank, soundId, bankSlot); }

// 0x4e3370
bool CAEAudioHardware::GetSoundLoadingStatus(int bank, int soundId, int bankSlot) { return m_pMP3BankLoader->GetSoundLoadingStatus(bank, soundId, bankSlot); }

// 0x4e3380
void CAEAudioHardware::PlayTrack(int trackId, int nextTrackId, int startMs, char trackFlags, bool userTrack, bool nextUserTrack) {
    m_nPlayingTrackFlags = trackFlags;
    m_streamThread.PlayTrack(trackId, nextTrackId, startMs, trackFlags, userTrack, nextUserTrack);
}

// 0x4e33b0
void CAEAudioHardware::StartTrackPlayback() { m_bStartTrackPlayback = 1; }

// 0x4e33c0
void CAEAudioHardware::StopTrack() {
    m_bStartTrackPlayback = 0;
    m_streamThread.StopTrack();
}

// 0x4e33e0
int CAEAudioHardware::GetTrackPlayTime() { return m_streamThread.GetTrackPlayTime(); }

// 0x4e33f0
int CAEAudioHardware::GetTrackLengthMs() { return m_streamThread.GetTrackLengthMs(); }

// 0x4e3400
int CAEAudioHardware::GetActiveTrackID() { return m_streamThread.GetActiveTrackID(); }

// 0x4e3410
int CAEAudioHardware::GetPlayingTrackID() { return m_streamThread.GetPlayingTrackID(); }

// 0x4e3420
char CAEAudioHardware::IsUserTrack() { return m_streamThread.IsUserTrack(); }

// the beats of the playing stream around its play position: up to 10 passed (+0xf64..) and 10 coming
// (+0xfb4..), copied with the flags behind them to out
// 0x4e3430
void CAEAudioHardware::GetBeatInfo(int* beatInfo) {
    if (m_streamThread.IsUserTrack() || m_streamThread.GetActiveTrackID() == -1) {
        m_bBeatInfoPresent = 0;
        memset(m_aBeats, 0, sizeof(m_aBeats));
    } else {
        CAEStreamingChannel* streamingChannel = m_pStreamingChannel;
        int* trackBeats = (int*)streamingChannel->GetTrackHeader();
        int playTime = m_streamThread.GetTrackPlayTime();
        int beatIndex = 0;
        if (playTime < 0 || trackBeats[0] < 0) {
            if (playTime != -7) {
                m_bBeatInfoPresent = 0;
                memset(m_aBeats, 0, sizeof(m_aBeats));
            }
        } else {
            int previousBeatIndex = m_nNextBeatIndex;
            if (previousBeatIndex >= 0) {
                playTime -= 50;
                if (playTime < 0)
                    playTime = 0;
            }
            m_nCurrentBeatType = 0;
            m_bBeatInfoPresent = 1;
            m_nNextBeatIndex = -1;
            memset(m_aBeats, 0, sizeof(m_aBeats));
            while (trackBeats[beatIndex * 2] < playTime && trackBeats[beatIndex * 2 + 1] > 0)
                beatIndex++;
            if (trackBeats[beatIndex * 2 + 1] > 0) {
                if (beatIndex != previousBeatIndex && beatIndex > 0)
                    m_nCurrentBeatType = trackBeats[beatIndex * 2 - 1];
                for (int i = 1; i <= 10; i++) {
                    if (beatIndex - i >= 0) {
                        m_aBeats[10 - i][0] = trackBeats[(beatIndex - i) * 2] - playTime;
                        m_aBeats[10 - i][1] = trackBeats[(beatIndex - i) * 2 + 1];
                    }
                }
                for (int i = 0; i < 10; i++) {
                    if (beatIndex + i < 1000 && trackBeats[(beatIndex + i) * 2 + 1] > 0) {
                        m_aBeats[10 + i][0] = trackBeats[(beatIndex + i) * 2] - playTime;
                        m_aBeats[10 + i][1] = trackBeats[(beatIndex + i) * 2 + 1];
                    }
                }
                m_nNextBeatIndex = beatIndex;
            } else if (beatIndex > 0) {
                for (int i = 1; i <= 10; i++) {
                    if (beatIndex - i >= 0) {
                        m_aBeats[10 - i][0] = trackBeats[(beatIndex - i) * 2] - playTime;
                        m_aBeats[10 - i][1] = trackBeats[(beatIndex - i) * 2 + 1];
                    }
                }
            }
        }
    }
    int* source = &m_aBeats[0][0];
    for (int i = 0; i < 0x2b; i++)
        *beatInfo++ = *source++;
}

// 0x4e3990
void CAEAudioHardware::SetBassSetting(char mode, float gain) {
    m_fBassGain = gain;
    m_nBassSetting = mode;
    m_pStreamingChannel->SetBassEQ(mode, gain);
}

// 0x4e39c0
void CAEAudioHardware::DisableBassEq() {
    float previousGain = m_fBassGain;
    int previousSetting = m_nBassSetting;
    m_fBassGain = 0.0f;
    m_nBassSetting = 0;
    m_pStreamingChannel->SetBassEQ(0, 0.0f);
    m_nBassSetting = previousSetting;
    m_fBassGain = previousGain;
}

// unreferenced: the stored mode and gain onto the streaming channel again (0x4e3990 inlined)
// 0x4e3a10
void CAEAudioHardware::EnableBassEq() { SetBassSetting((char)m_nBassSetting, m_fBassGain); }

// 0x4e3a60
void CAEAudioHardware::SetChannelFlags(short channel, unsigned short channelSlot, short value) {
    if (channel < 0)
        return;
    if (channelSlot < m_aNumChannelsInSlot[channel])
        m_aChannelFlags[channelSlot + channel] = value;
}

// 0x4e3a90
void CAEAudioHardware::SetMusicMasterScalingFactor(float factor) { m_fMusicMasterScalingFactor = factor; }

// 0x4e3aa0
void CAEAudioHardware::SetEffectsMasterScalingFactor(float factor) { m_fEffectsMasterScalingFactor = factor; }

// 0x4e3ab0
void CAEAudioHardware::SetMusicFaderScalingFactor(float factor) { m_fMusicFaderScalingFactor = factor; }

// 0x4e3ac0
void CAEAudioHardware::SetEffectsFaderScalingFactor(float factor) { m_fEffectsFaderScalingFactor = factor; }

// 0x4e3ad0
float CAEAudioHardware::GetEffectsMasterScalingFactor() { return m_fEffectsMasterScalingFactor; }

// 0x4e3ae0
float CAEAudioHardware::GetMusicMasterScalingFactor() { return m_fMusicMasterScalingFactor; }

// 0x4e3af0
float CAEAudioHardware::GetEffectsFaderScalingFactor() { return m_fEffectsFaderScalingFactor; }

// 0x4e3b00
void CAEAudioHardware::SetNonStreamFaderScalingFactor(float factor) { m_fNonStreamFaderScalingFactor = factor; }

// 0x4e3b10
void CAEAudioHardware::SetStreamFaderScalingFactor(float factor) { m_fStreamFaderScalingFactor = factor; }

// 0x4e3b20
char CAEAudioHardware::IsStreamingFromDVD() { return m_pMP3TrackLoader->IsStreamingFromDVD(); }

// 0x4e3b30
unsigned char CAEAudioHardware::GetDVDDriveLetter() { return m_pMP3TrackLoader->GetDVDDriveLetter(); }

// 0x4e3b40
bool CAEAudioHardware::CheckDVD() { return m_pMP3TrackLoader->IsCurrentAudioStreamAvailable(); }

// 0x4e3b50
void CAEAudioHardware::PauseAllSounds() {
    if (m_bInitialised) {
        for (int i = 0; i < (unsigned short)m_nNumChannels; i++) {
            CAEAudioChannel** channels = m_aChannels + i;
            (*channels)->SetFrequencyScalingFactor(0.0f);
        }
    }
}

// 0x4e3ba0
void CAEAudioHardware::ResumeAllSounds() {
    if (m_bInitialised) {
        RescaleChannelVolumes();
        return;
    }
}

// Sound hardware start-up (DirectSound 8 through EAX.DLL).
extern "C" HRESULT WINAPI EAXDirectSoundCreate8(LPCGUID guid, LPDIRECTSOUND8* ds, LPUNKNOWN outer); // 0x852be0: EAX.DLL #6

// 0x4e3bb0
bool CAEAudioHardware::InitDirectSoundListener(int channels, int rate, int bits) {
    IDirectSoundBuffer* primary = 0;
    if (!m_pDirectSound)
        return false;
    DSBUFFERDESC desc = {0};
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D;
    if (FAILED(m_pDirectSound->CreateSoundBuffer(&desc, &primary, 0)))
        return false;
    WAVEFORMATEX wf = {0};
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = (WORD)channels;
    wf.wBitsPerSample = (WORD)bits;
    wf.nBlockAlign = (WORD)((bits >> 3) * channels);
    wf.nSamplesPerSec = rate;
    wf.nAvgBytesPerSec = wf.nBlockAlign * rate;
    if (FAILED(primary->SetFormat(&wf)))
        return false;
    IDirectSound3DListener** listener = &m_pListener;
    if (FAILED(primary->QueryInterface(gIID_IDirectSound3DListener, (void**)listener))) {
        if (primary)
            primary->Release();
        return false;
    }
    (*listener)->SetPosition(0.0f, 0.0f, 0.0f, DS3D_DEFERRED);
    (*listener)->SetOrientation(0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f, DS3D_DEFERRED);
    (*listener)->SetRolloffFactor(0.0f, DS3D_DEFERRED);
    (*listener)->SetDopplerFactor(0.0f, DS3D_DEFERRED);
    (*listener)->CommitDeferredSettings();
    if (primary)
        primary->Release();
    primary = 0;
    Query3DSoundEffects();
    return true;
}

// Deleting destructors of the loaders, emitted by the delete expressions below.
// 0x4e2a30 target: ??_GCAEMP3BankLoader@@QAEPAXI@Z
// 0x4e2a60 target: ??_GCAEMP3TrackLoader@@QAEPAXI@Z

// 0x4e3d50
void CAEAudioHardware::Terminate() {
    m_bInitialised = 0;
    CAEStreamThread* stream = &m_streamThread;
    stream->Shutdown();
    gVolumeFader.Shutdown();
    stream->WaitForExit();
    gVolumeFader.WaitForThread();

    CAEAudioChannel** channels = m_aChannels;
    int n = 0x40;
    do {
        if (*channels) {
            delete *channels;
            *channels = 0;
        }
        channels++;
    } while (--n);
    if (m_pMP3BankLoader) {
        delete m_pMP3BankLoader;
        m_pMP3BankLoader = 0;
    }
    if (m_pMP3TrackLoader) {
        delete m_pMP3TrackLoader;
        m_pMP3TrackLoader = 0;
    }
    IDirectSound3DListener*& listener = m_pListener;
    if (listener)
        listener->Release();
    IDirectSound8* device = m_pDirectSound;
    listener = 0;
    if (device)
        device->Release();
    m_pDirectSound = 0;
}

// 0x4e3e40
void CAEAudioHardware::Service() {
    IsForegroundApp();
    IDirectSound3DListener* listener = m_pListener;
    listener->CommitDeferredSettings();
    RescaleChannelVolumes();
    if (m_n3dEffectsQueryResult)
        UpdateReverbEnvironment();
    for (int i = 1; i < (int)m_nNumChannels; i++)
        m_aChannels[i]->SynchPlayback();
    for (int i = 1; i < (int)m_nNumChannels; i++)
        m_aChannels[i]->Service();
    m_pMP3BankLoader->UpdateVirtualChannels(m_aVirtualChannelBankSlots, m_aVirtualChannelSoundLengths, m_aVirtualChannelLoopTimes);
    m_pMP3BankLoader->Service();
    if (m_bStartTrackPlayback) {
        m_pStreamingChannel->Play(0, (unsigned char)m_nPlayingTrackFlags, 1.0f);
        m_bStartTrackPlayback = 0;
    }
}

// 0x4e3f40
bool CAEAudioHardware::Initialise() {
    m_bStartTrackPlayback = 0;
    m_pMP3BankLoader = new CAEMP3BankLoader;
    m_pMP3TrackLoader = new CAEMP3TrackLoader;
    if (!m_pMP3BankLoader->Initialise())
        return false;
    if (!(m_pMP3TrackLoader)->Initialise())
        return false;
    CoInitialize(0);
    IDirectSound8** ds = &m_pDirectSound;
    if (FAILED(EAXDirectSoundCreate8(0, ds, 0)))
        return false;
    m_dsCaps.dwSize = sizeof(DSCAPS);
    (*ds)->GetCaps(&m_dsCaps);
    if (FAILED((*ds)->SetCooperativeLevel(gp_ca3dc0->hWnd, DSSCL_PRIORITY)))
        return false;
    if (!InitDirectSoundListener(2, 48000, 16))
        return false;
    (*ds)->GetSpeakerConfig(&m_nSpeakerConfig);
    CAEStreamingChannel* stream = new CAEStreamingChannel(*ds, 0);
    m_pStreamingChannel = stream;
    stream->Initialise();
    unsigned n = m_dsCaps.dwFreeHw3DAllBuffers;
    if (n >= 24) {
        if (n >= 64)
            n = 64;
        m_nNumChannels = (short)(n - 7);
        m_bHardwareMixAvailable = 1;
        gVolumeFader.m_nNumAvailableBuffers = 7;
    } else {
        m_nNumChannels = 0x30;
        m_bHardwareMixAvailable = 0;
        gVolumeFader.m_nNumAvailableBuffers = 0x30;
    }
    for (int i = 1; i < (unsigned short)m_nNumChannels; i++) {
        m_aChannels[i] = new CAEStaticChannel(*ds, (short)i, m_bHardwareMixAvailable != 0, 44100, 16);
    }
    m_aChannels[0] = m_pStreamingChannel;
    m_pStreamingChannel->SetVolume(-100.0f);
    m_aChannelFlags[0] = 0x37;
    if (gMenu.field_c1) {
        gUserTracks.ScanUserTracks();
        for (;;) {
            int st = gUserTracks.m_scanState;
            if ((unsigned)(st - 2) <= 1)
                gUserTracks.m_scanState = 0;
            if (st != 1)
                break;
            Sleep(100);
        }
    }
    gVolumeFader.Initialise();
    gVolumeFader.Start();
    gUserTracks.Initialise();
    m_streamThread.Initialise(m_pStreamingChannel);
    m_streamThread.Resume();
    m_nNumAvailableChannels = m_nNumChannels;
    m_bInitialised = 1;
    return true;
}

#define RAND_SCALE (1.0f / 32768.0f)

// 0x4e4240
int RandomTrackIndex(int lo, int hi) {
    float r = (float)((rand() & 0xffff) * RAND_SCALE);
    return (int)(r * (hi - lo + 1)) + lo;
}

// 0x4e4280
float RandomFloatInRange(float lo, float hi) {
    float r = (float)((double)rand() / 32767.0);
    return (hi - lo) * r + lo;
}

// 0x4e42c0
bool RandomBool(float p) {
    if (p >= 1.0) return true;
    int n = rand();
    float r = (float)((double)n / 32767.0);
    float lo = 0.0f, hi = 1.0f;
    r = (hi - lo) * r + lo;
    return r < p ? true : false;
}

// a mission audio id: below 1800 none; 1800..1999 the bank by table (no single sound); 0xffff bank 0x123
// (sound 0 or 2 by the slot); else bank 0x93 + (id - 2000) / 200, sound (id - 2000) % 200
// 0x4e4310
bool GetBankAndSoundFromScriptSlotAudioEvent(int* id, int* bank, int* sfx, int slot) {
    if (*id < 1800)
        return false;
    if (*id < 2000) {
        *bank = gMissionAudioBanks[*id];
        *sfx = -1;
        return true;
    }
    if (*id == 0xffff) {
        *bank = 0x123;
        if ((unsigned)slot <= 3)
            *sfx = slot % 2 * 2;
        else
            *sfx = 0;
        return true;
    }
    float f = (float)((*id - 2000) / 200.0);
    *bank = (int)(float)floor(f) + 0x93;
    *sfx = (*id - 2000) % 200;
    return true;
}

// piecewise linear lookup of x in n (x, y) pairs
// 0x4e43e0
float GetPiecewiseLinear(float x, short n, float* t) {
    if (x > t[n * 2 - 2])
        return t[n * 2 - 1];
    if (x <= t[0])
        return t[1];
    short k = 0;
    while (k < n && !(x <= t[k * 2]))
        k++;
    float* p = t + k * 2;
    float r = (x - t[k * 2 - 2]) / (p[0] - p[-2]);
    float v = (p[1] - p[-1]) * r + p[-1];
    return v;
}

// the player's vehicle, else the vehicle the player ped stands on
// 0x4e4470
void* FindVehicleOfPlayer() {
    CVehicle* v = FindPlayerVehicle(gPlayerIndex, true);
    CPlayerPed* p = FindPlayerPed(-1);
    CEntity* s;
    if (v || !p || !(s = p->m_attachedTo) || (s->m_typeStatus & 7) != 2)
        return (void*)v;
    return s;
}

// 0x4e44b0
float AudioLog10(float x) {
    if (x >= 0.00001f)
        return log10f(x);
    return -5.0f;
}

// 0x4e44e0
unsigned __int64 CAEAudioUtility::GetCurrentTimeInMS() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (unsigned __int64)((double)now.QuadPart / (double)gAudioPerformanceFrequency.QuadPart * 1000.0 - (double)gAudioStartTimeMs);
}

// bytes to ms for a rate and a channel count
// 0x4e4540
int ConvertFromBytesToMS(int bytes, int rate, unsigned short channels) {
    float b = (float)(unsigned)bytes;
    float n = (float)(unsigned)(channels * rate);
    return (int)floor(b / (n * 0.002f));
}

// ms to bytes (block aligned) for a rate and a channel count
// 0x4e45a0
int ConvertFromMSToBytes(int ms, int rate, unsigned short channels) {
    float n = (float)(unsigned)(channels * rate);
    float m = (float)(unsigned)ms;
    float p = (float)(n * (double)0.002f * m);
    int v = (int)floor(p);
    return v + v % (int)(channels * 2);
}

// 0x4e4610
int ConvertFromBytesToMSCopy(int bytes, int rate, unsigned short channels) {
    float b = (float)(unsigned)bytes;
    float n = (float)(unsigned)(channels * rate);
    return (int)floor(b / (n * 0.002f));
}

// an unreferenced second copy of 0x4e45a0
// 0x4e4670
int ConvertFromMSToBytesCopy(int ms, int rate, unsigned short channels) {
    float n = (float)(unsigned)(channels * rate);
    float m = (float)(unsigned)ms;
    float p = (float)(n * (double)0.002f * m);
    int v = (int)floor(p);
    return v + v % (int)(channels * 2);
}

// 0x4e46e0
float CAESound::GetVolume() { return m_Volume; }

// 0x4e46f0
void CAESound::SetVolume(float volume) { m_Volume = volume; }

// 0x4e4700
float CAESound::GetSpeed() { return m_Speed; }

// 0x4e4710
void CAESound::SetSpeed(float speed) { m_Speed = speed; }

// 0x4e4720
void CAESound::SetEnvironmentFlags(short flags) { m_Flags = flags; }

// 0x4e4730
int CAESound::GetEvent() { return m_Event; }

// 0x4e4740
void CAESound::SetEvent(int event) { m_Event = event; }

// 0x4e4750
float CAESound::GetClientVariable() { return m_ClientVariable; }

// 0x4e4760
void CAESound::SetClientVariable(float value) { m_ClientVariable = value; }

// 0x4e4770
int CEntity::IsPhysical() {
    if ((unsigned)(m_typeStatus & 7) > 1 && (unsigned)(m_typeStatus & 7) < 5) {
        return 1;
    }
    return 0;
}

// 0x4e4790
void CAECollisionAudioEntity::InitialisePostLoading() {
    AEAudioHardware.LoadSoundBank(0x27, 2);
    AEAudioHardware.LoadSoundBank(0x1b, 3);
}

// the collision sound slots (300 of 0x14 at +0x208, count at +0x204): finished ones (state 2) past
// their time are freed (the sound stopped through 0x4fb700)
// 0x4e4a20
void CAECollisionAudioEntity::Service() {
    unsigned now = gTimeMs;
    tCollisionSound* entry = m_CollisionSoundList;
    int n = 300;
    do {
        if (entry->Status == COLLISION_SOUND_LOOPING && now >= entry->LoopStopTimeMs) {
            if (entry->Sound)
                entry->Sound->StopSoundAndForget();
            entry->EntityA = 0;
            entry->EntityB = 0;
            entry->SurfaceA = entry->SurfaceB = tCollisionSound::UNUSED_SURFACE;
            entry->Sound = 0;
            entry->Status = COLLISION_SOUND_INACTIVE;
            m_NumActiveCollisionSounds--;
        }
        entry++;
    } while (--n);
}

// every slot in state 2 is freed
// 0x4e4a90
void CAECollisionAudioEntity::Reset() {
    for (int i = 0; i < 300; i++) {
        if (m_CollisionSoundList[i].Status == COLLISION_SOUND_LOOPING) {
            if (m_CollisionSoundList[i].Sound)
                m_CollisionSoundList[i].Sound->StopSoundAndForget();
            m_CollisionSoundList[i].EntityA = 0;
            m_CollisionSoundList[i].EntityB = 0;
            m_CollisionSoundList[i].SurfaceA = m_CollisionSoundList[i].SurfaceB = tCollisionSound::UNUSED_SURFACE;
            m_CollisionSoundList[i].Sound = 0;
            m_CollisionSoundList[i].Status = COLLISION_SOUND_INACTIVE;
            m_NumActiveCollisionSounds--;
        }
    }
}

// Provisional names: these unused per-unit products are 0.0004f * 10.0.
// Their original purpose is unknown; keep both pinned constants and initializer emissions.
// 0x899dd0 target: ??__EgAudioHardwareInitScale@@YAXXZ
float gAudioHardwareInitScale = gAudioHardwareInitScaleBase * 10.0; // 0xbd6f54
// 0x899e00 target: ??__EgCollisionAudioInitScale@@YAXXZ
float gCollisionAudioInitScale = gCollisionAudioInitScaleBase * 10.0; // 0xbd6f5c

// Provisional lifetime-anchor name: original object identity is unknown; its dtor is empty.
// 0x899df0 target: ??__EgAudioHardwareLifetimeAnchor@@YAXXZ
// 0x89d530 target: ??__FgAudioHardwareLifetimeAnchor@@YAXXZ
CAudioHardwareLifetimeAnchor gAudioHardwareLifetimeAnchor;

// the sound hardware object; its dtor (implicit) only destroys the stream thread (0x4fe400)
// 0x899e20 target: ??__EAEAudioHardware@@YAXXZ
// 0x89d540 target: ??__FAEAudioHardware@@YAXXZ
CAEAudioHardware AEAudioHardware; // 0xbd6f60

// the volume fader (its ctor and empty dtor are in Managers/AESoundManager.cpp)
// 0x899e40 target: ??__EgVolumeFader@@YAXXZ
// 0x89d550 target: ??__FgVolumeFader@@YAXXZ
CAESmoothFadeThread gVolumeFader; // 0xbd7f78

// 0x4e47b0
void CAECollisionAudioEntity::ReportGlassCollisionEvent(int ev, CVector* pos, int time) {
    float speed = 1.0f;
    short sfx;
    switch (ev) {
        case 0x7b:
            sfx = 0x33;
            break;
        case 0x7c:
            sfx = 0x44;
            break;
        case 0x7d:
            sfx = 0x38;
            speed = 0.75f;
            break;
        case 0x7e:
            sfx = 0x38;
            break;
        case 0x7f:
            sfx = RandomTrackIndex(15, 18);
            break;
        case 0x80:
            sfx = RandomTrackIndex(15, 18);
            speed = 0.56f;
            break;
        default:
            return;
    }
    m_Sound.Initialise(2, sfx, this, *pos, (float)gFrontendVolumes[ev], 1.5f, speed, 1.0f,
                       false, 0, 0.0f, 0);
    if (time) {
        m_Sound.m_Speed = 0.0f;
        m_Sound.m_ClientVariable = (float)(gTimeMs + time);
        m_Sound.m_Event = ev;
        m_Sound.m_Flags = 4;
    }
    AESoundManager.RequestNewSound(&m_Sound);
}

// 0x4e48e0
void CAECollisionAudioEntity::ReportWaterSplashAtPosition(CVector pos, float vol) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2)) {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(0x27, 2);
        return;
    }
    vol = gFrontendVolumes[0x76] + vol;
    m_Sound.Initialise(2, 0x43, this, pos, vol, 2.5f, 1.26f, 1.0f, false, 4, 0.0f, 0);
    m_Sound.m_Event = 1;
    AESoundManager.RequestNewSound(&m_Sound);
    m_Sound.Initialise(2, 0x42, this, pos, vol, 2.5f, 0.0f, 1.0f, false, 4, 0.0f, 0);
    m_Sound.m_Event = 2;
    m_Sound.m_ClientVariable = (float)(gTimeMs + 166);
    AESoundManager.RequestNewSound(&m_Sound);
}
