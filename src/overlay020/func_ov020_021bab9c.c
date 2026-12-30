typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
} Ov020Effect;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;
extern u32 Card_GetType(int id);
extern void Ov020_SetDuelRecord(int id, int value);
extern void Ov020_AddToDuelRecord(int id, int amount);

void func_ov020_021bab9c(Ov020Effect *effect) {
    if (gOv020_DuelInfo.localPlayer != (effect->player ^ effect->swapPlayer)) {
        return;
    }
    if (Card_GetType(effect->id) == 0x17) {
        Ov020_SetDuelRecord(0x1d, 1);
        if (effect->category == 0) {
            Ov020_AddToDuelRecord(12, 1);
        }
    } else if (Card_GetType(effect->id) == 0x16) {
        Ov020_SetDuelRecord(0x1c, 1);
        if (effect->category == 0) {
            Ov020_AddToDuelRecord(11, 1);
        }
    }
    switch (effect->id) {
    case 0x162d:
        Ov020_SetDuelRecord(0x32, 1);
        return;
    case 0x16a3:
        Ov020_SetDuelRecord(0x34, 1);
        return;
    case 0x16cf:
        Ov020_SetDuelRecord(0x35, 1);
        return;
    case 0x16dc:
        Ov020_SetDuelRecord(0x36, 1);
        return;
    case 0x17a8:
        Ov020_SetDuelRecord(0x37, 1);
        return;
    case 0x17ca:
        Ov020_SetDuelRecord(0x38, 1);
        return;
    case 0x184e:
        Ov020_SetDuelRecord(0x39, 1);
        return;
    case 0x188d:
        Ov020_SetDuelRecord(0x3a, 1);
        return;
    }
}
