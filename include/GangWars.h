#pragma once

// Static-only class: only its static functions are declared.

class CGangWars {
public:
    static float TerritoryUnderControlPercentage; // 0x9e263c
    static float GetTerritoryUnderControlPercentage(); // 0x479f80
};

// declared for the units that call them (tools/declhome.py --move)
struct CZone;
struct CZoneInfo;
extern int g_9147a8;                                // 0x9147a8
extern unsigned char gGangColR[12]; // 0x944164
extern unsigned char gGangColG[12]; // 0x944170
extern unsigned char gGangColB[12]; // 0x94417c
extern int g_9e25e4;                                                                     // 0x9e25e4
extern float gGangWarsTimeTillNextAttack;                      // 0x9e25e8
extern int gGangWarsState2; // 0x9e25ec
extern int g_9e25f0; // 0x9e25f0
extern unsigned gGangZoneLastSeen; // 0x9e25f4 (unsigned, as in GangWars.cpp)
extern int gGangWaveBase; // 0x9e25f8
extern float gGangWarsProvocation;                                                                            // 0x9e25fc
extern unsigned g_9e2600; // 0x9e2600 (unsigned: the timer is unsigned in GangWars.cpp)
extern int gGangWarsState;                                                                              // 0x9e2604
extern float g_9e2620;                                                                     // 0x9e2620
extern int gGangIndex; // 0x9e2624
extern char gGangWarsTrainingMission;                       // 0x9e2631
extern int gGangBlip;                                                                       // 0x9e2638
extern CVector gOffensiveStartPos; // 0x9e2648 (GangWars.cpp)
void AddGangNearPosition(unsigned* mask); // 0x446c00
void AddGangWarZone(int zone);                       // 0x446f20
bool AttackWaveOvercome();                                                                        // 0x448a30
unsigned CalculateTimeTillNextAttack();                                                           // 0x446c80
void ClearSpecificZonesToTriggerGangWar();                                         // 0x446f00
bool CreateAttackWave(int wave, int n);                                                           // 0x4476d0
bool CreateDefendingGroup(int unused);                                                            // 0x448290 (the callers push an argument it never reads)
void DoStuffWhenPlayerVictorious();                                                               // 0x449300
void EndGangWar(char);                           // 0x4493d0
void Func_4467b0(int a0);                                            // 0x4467b0
void InitGangWarsAtStartOfGame();                        // 0x446780
void MakeEnemyGainInfluenceInZone(int gang, int amount);                                          // 0x448ed0
bool MakePlayerGainInfluenceInZone(float f);                                                      // 0x448d70
int ReleasePedsInAttackWave(char blips, char wander);                                             // 0x448b40 (count of peds released; defined above)
void StartDefensiveGangWar();                                                                     // 0x447220
void StartOffensiveGangWar();                                                                     // 0x448f50
void StrengthenPlayerInfluenceInZone(int a);                                                      // 0x448e50
void UpdateGangWars();                          // 0x449510
void UpdateTerritoryUnderControlPercentage();                                                     // 0x446ce0
extern int gTerritoryCounts_446[3];    // 0x9e25cc the top 3 gangs' territory counts (stats 0x14b-0x14d)
extern int gTerritoryFactions_446[3];  // 0x9e25d8 the top 3 gangs
extern unsigned char* g_9e262c;                                                            // 0x9e262c a zone info (0x11 bytes each at 0xc2eff8) or 0
extern CVector gAttackPos_9e2654;                                                          // 0x9e2654 the gang war attack target (x, y, z)
extern CZone* gGangZone;                                                                    // 0x9e2628 a navigation zone (0x20 bytes each at 0xc309a0) or 0

// declared for the units that call them (tools/declhome.py --move)
struct CZone;
struct CZoneInfo;
bool IsZoneInfoListed(CZoneInfo* info);      // 0x446e80
