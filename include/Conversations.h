#pragma once
// Ped conversations (CConversationNode, CConversationForPed,
// CTempConversationNode; same field order, widths and behaviour). The three tables are the statics of
// its CConversations: 14 conversations, 12 temporary nodes (the draft being set up), 50 nodes.
class CPed;
class CEntity;

// one line of a conversation (0x18): the text key, the nodes the player's yes / no answers lead to (-1 none)
// and the speech of the line and of the two answers (a negative speech is a mission audio)
class CConversationNode {
public:
    char name[8];  // +0x0 m_Name
    short yes;     // +0x8 m_NodeYes
    short no;      // +0xa m_NodeNo
    int speech;    // +0xc m_Speech
    int yesSpeech; // +0x10 m_SpeechY
    int noSpeech;  // +0x14 m_SpeechN
    void ClearRecursively(); // 0x43cca0 clears the yes / no subtrees first, then the node
    // Inline in the original (0x43cca0 and 0x43cd50 hold copies); the store order is the original's.
    void Clear() {
        name[0] = 0;
        no = -1;
        yes = -1;
        yesSpeech = 0;
        noSpeech = 0;
        speech = 0;
    }
};
typedef char CConversationNode_size_check[sizeof(CConversationNode) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

// a node of the conversation being set up (0x2c): names of the yes / no nodes, resolved to slots when done
class CTempConversationNode {
public:
    char name[8];    // +0x0 m_Name
    char yesName[8]; // +0x8 m_NameNodeYes
    char noName[8];  // +0x10 m_NameNodeNo
    int index;       // +0x18 m_FinalSlot: the slot in the node table
    short yes;       // +0x1c m_NodeYes
    short no;        // +0x1e m_NodeNo
    int speech;      // +0x20 m_Speech
    int yesSpeech;   // +0x24 m_SpeechY
    int noSpeech;    // +0x28 m_SpeechN
};
typedef char CTempConversationNode_size_check[sizeof(CTempConversationNode) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

// a ped's conversation with the player (0x1c)
class CConversationForPed {
public:
    int firstNode;           // +0x0 m_FirstNode
    int currentNode;         // +0x4 m_CurrentNode
    CPed* ped;               // +0x8 m_pPed
    unsigned lastChange;     // +0xc m_LastChange
    unsigned lastTimeClose;  // +0x10 m_LastTimeWeWereCloseEnough
    int status;              // +0x14 m_Status: 0 inactive, 1 player speaking, 2 ped speaking, 3 waiting for input
    char enabled;            // +0x18 m_Enabled (stored as the caller's byte, no normalising)
    char suppressSubtitles;  // +0x19 m_SuppressSubtitles
    char pad_1a[2];
    void Clear(bool dontClearNodes);                             // 0x43cd00
    bool IsPlayerInPositionForConversation(int randomConversation); // 0x43d240 (the flag also checks the player's group)
    __declspec(noinline) void Update();                          // 0x43e860
};
typedef char CConversationForPed_size_check[sizeof(CConversationForPed) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

extern CConversationForPed gConversations[14];           // 0x9e0ce0 CConversations::m_Conversations
extern CTempConversationNode gTempConversationNodes[12]; // 0x9e0e68 CConversations::m_aTempNodes
extern CConversationNode gConversationNodes[50];         // 0x9e1078 CConversations::m_Nodes

// scripted conversations: path helpers and the node test (src/Entity/Ped/Conversations.cpp)
void PathPositionAndSpeed(const CVector* a, const CVector* b, const CVector* da, const CVector* db, float t, int time,
                          CVector* pos, CVector* speed); // 0x43f0b0
bool IsConversationAtNode(char* nodeName, CPed* ped); // 0x43d630 (upper-cases nodeName in place)

// Defined in Conversations.cpp
void ClearConversationsForPed(CPed* p); // 0x43cef0
extern int gSettingUpConversationNumNodes; // CConversations::m_SettingUpConversationNumNodes
extern CEntity* gSettingUpConversationPed; // CConversations::m_pSettingUpConversationPed
extern int gAwkwardSayStatus; // 0x9e0cd4 CConversations::m_AwkwardSayStatus
void AwkwardSay(int whatToSay, CPed* speakingPed); // 0x43cdb0
void StartSettingUpConversation(CPed* ped); // 0x43cde0
void SetUpConversationNode(const char* key, const char* yes, const char* no, int speech, int yesSpeech, int noSpeech); // 0x43ce10
void EnableConversation(CPed* ped, int enabled); // 0x43d030
int GetConversationStatus(CPed* ped); // 0x43d080
bool IsConversationGoingOn(); // 0x43d0c0
void DoneSettingUpConversation(int suppressSubtitles); // 0x43d3e0

// declared for the units that call them (tools/declhome.py --move)
void ClearPedToPlayerConversations();                        // 0x43d0e0
void InitConversations();                        // 0x43cd50
void InitDarkel();                        // 0x43f6f0
int IsPedTypeFemale(int pedType);           // 0x43cc30 (Conversations.cpp)
char PedIsInPositionForConversation(CPed* ped, int a);                                             // 0x43d6d0
void UpdatePedToPlayerConversations();                          // 0x43d720
void UpdateRecords();                          // 0x43ec60
extern const unsigned short gNoSuffixWord;
extern const unsigned short gYesSuffixWord;
