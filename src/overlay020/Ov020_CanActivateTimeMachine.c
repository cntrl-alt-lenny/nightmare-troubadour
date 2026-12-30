typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 controller : 1;
    u32 unk0_9 : 5;
    u32 countsAsDestroyed : 1;
    u32 battleLoss : 1;
    u32 unk0_16 : 2;
    u32 destination : 4;
    u32 unk0_22 : 10;
} UnkEventDetail;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[3];
    UnkEventDetail departure;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    char pad0[0x4c8];
    u32 eventCount;
    char pad4cc[4];
    u8 events[0x20];
} UnkState;

extern UnkState gOv020_Chain;
extern UnkEventDetail gOv020_Chain_EventDetails[];
extern int Ov020_CanSpecialSummon(int player);
extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_FindFreeMonsterZone(int player);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_HasFaceUpToonWorld(int arg);

int Ov020_CanActivateTimeMachine(Ov020Effect *effect) {
    int count = 0;
    u32 i;
    u32 location;
    u8 player, area;
    u16 index;
    Ov020CardWord *card;

    if (effect->event != 22) {
        return count;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return count;
    }
    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        if (gOv020_Chain.events[i] == 22 &&
            gOv020_Chain_EventDetails[i].battleLoss &&
            gOv020_Chain_EventDetails[i].countsAsDestroyed &&
            gOv020_Chain_EventDetails[i].destination == 14) {
            count++;
        }
    }
    if (count == 1) {
        UnkEventDetail *departure = &effect->departure;

        if (departure->battleLoss && departure->countsAsDestroyed &&
            departure->destination == 14) {
            location = Ov020_FindCard(departure->copy);
            player = location;
            area = (u16)location >> 8;
            index = location >> 16;
            if (Ov020_FindFreeMonsterZone(departure->controller) < 0) {
                return 0;
            }
            if (area == 14) {
                card = Ov020_GetCardWord(player, area, index);
                if (Card_IsMonster(card->id) &&
                    Ov020_CanSpecialSummonFromGrave(effect->player, player, index)) {
                    if (!Card_IsToon(card->id) || !Card_IsSpecialSummonOnly(card->id) ||
                        Ov020_HasFaceUpToonWorld(effect->player)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
