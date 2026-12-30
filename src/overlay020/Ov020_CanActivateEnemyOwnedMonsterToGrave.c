typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 controller : 1;
    u32 unk0_9 : 9;
    u32 destination : 4;
    u32 unk0_22 : 10;
} SlotDepartureEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u8 pad4[0x14 - 0x4];
    SlotDepartureEvent departure;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

extern void *Ov020_GetCardWordByCopy(int copy);
extern int Card_IsMonster(int id);

int Ov020_CanActivateEnemyOwnedMonsterToGrave(Ov020Effect *effect) {
    if (effect->event == 0x16) {
        SlotDepartureEvent *details = &effect->departure;
        Ov020CardWord *card = Ov020_GetCardWordByCopy(details->copy);

        if (card == 0) {
            return 0;
        }
        if (details->controller == effect->player) {
            return 0;
        }
        if (card->player != 1 - effect->player) {
            return 0;
        }
        if (details->destination != 0xe) {
            return 0;
        }
        return Card_IsMonster(card->id) != 0;
    }
    return 0;
}
