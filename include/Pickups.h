#pragma once
#include "Pickup.h"
#include "Vector.h"
class CEntity;
// CPickups: the pickup manager (static functions over gPickups, defined in unit_458e20.cpp).
// Names from gta-reversed (Pickups.h / Pickups.cpp), each matched to the function here by behaviour.
// Argument types are the ones the original's callers use here (handles are ints, positions by value).
class CPickups {
public:
    static void Init();                                                           // 0x458e20
    static int ModelForWeapon(int weaponType);                                    // 0x458ec0
    static int WeaponForModel(int modelId);                                       // 0x458ee0
    static bool IsPickUpPickedUp(int handle);                                     // 0x458f50
    static void PassTime(unsigned int time);                                      // 0x459580
    static void RenderPickUpText();                                               // 0x4593a0
    static void AddToCollectedPickupsArray(unsigned int pickupIndex);             // 0x459640
    static unsigned int GetNewUniquePickupIndex(unsigned int pickupIndex);        // 0x45b160
    static int GetUniquePickupIndex(int pickupIndex);                             // 0x459680
    static int GetActualPickupIndex(int handle);                                  // 0x4596a0
    static CPickup* FindPickUpForThisObject(CEntity* object);                        // 0x459540
    static const char* FindStringForTextIndex(int index);                         // 0x459970
    static int FindTextIndexForString(const char* message);                       // 0x459920
    static void UpdateMoneyPerDay(int handle, short money);                       // 0x459ae0
    static void DoMoneyEffects(CEntity* entity);                                  // 0x459220
    static void DoPickUpEffects(CEntity* object);                                    // 0x459c10
    static void DoCollectableEffects(CEntity* entity);                            // 0x45a3a0
    static void DoMineEffects(CEntity* entity);                                   // 0x45a6f0
    static void RemoveUnnecessaryPickups(const CVector* posn, float radius);      // 0x45aa40
    static void RemoveMissionPickUps();                                           // 0x45b550
    static void RemovePickupObjects();                                            // 0x459890
    static void PickedUpOyster();                                                 // 0x4596d0
    static void PickedUpHorseShoe();                                              // 0x4597a0
    static void PictureTaken();                                                   // 0x45b1b0
    static char PlayerCanPickUpThisWeaponTypeAtThisMoment(int weaponType);        // 0x4598e0
    static bool TryToMerge_WeaponType(float x, float y, float z, int weaponType, char pickupType, int ammo, int unk); // 0x4599e0
    static bool TestForPickupsInBubble(float x, float y, float z, float radius);  // 0x45ab50
    static char GivePlayerGoodiesWithPickUpMI(short modelId, int playerId);       // 0x45ac00
    static int GenerateNewOne(CVector pos, int model, unsigned char type, int ammo, unsigned int money, bool forced, const char* name); // 0x45b650
    static void GenerateNewOne_WeaponType(CVector pos, int weaponType, unsigned char pickupType, int ammo, bool isEmpty, const char* message); // 0x45ba10
    static void RemovePickUp(int handle);                                         // 0x45ba60
    static void RemovePickUpsInArea(float minX, float maxX, float minY, float maxY, float minZ, float maxZ); // 0x45b480
    static void Update();                                                         // 0x45d540
    static void CreateSomeMoney(CVector coors, int amount);                       // 0x45d0c0
    static void CreatePickupCoorsCloseToCoors(float inX, float inY, float inZ, float* outX, float* outY, float* outZ); // 0x45d1e0
    static void DetonateMinesHitByGunShot(const CVector& shotOrigin, const CVector& shotTarget); // 0x45d810
    static void ReInit();                                                         // 0x45b5d0
};
void ModifyStringLabelForControlSetting(char* label); // 0x458f90 (name from gta-reversed)

// queued pickup texts (0x24 each at 0x9f0098, count ms_NumMessages 0x9f0090): position, scale, colour, flags (bit 1:
// text is a key with numbers), a money value or a text
// names from gta-reversed (tPickupMessage; its Pos is x, y here; Flags bit 0 IsOutOfStock, bit 1 IsPropertyForSale)
struct tPickupMessage {
    float x, y;                // +0x0
    int WeaponType;            // +0x8
    float Width, Height;       // +0xc
    unsigned char r, g, b, a;  // +0x14
    unsigned char Flags, Bonus, pad[2]; // +0x18
    int Price;                 // +0x1c
    const char* Text;          // +0x20
};
typedef char tPickupMessage_size_check[sizeof(tPickupMessage) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
extern tPickupMessage ms_Messages[16]; // 0x9f0098 16 entries: bound ms_NumMessages <= 15 (unit_458e20.cpp:402); gap to 0x9f02d8 exact (576 = 16 * 36)

// Defined in Pickups.cpp
class CVehicle;
bool IsPlaybackGoingOnForCar(CVehicle* veh); // 0x45dd80
extern char gUseCarAI[16]; // 0x9f50c0 (indexed by the signed byte at vehicle +0x424)
