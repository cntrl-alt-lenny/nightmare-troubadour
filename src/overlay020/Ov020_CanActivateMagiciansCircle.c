typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
} Ov020Effect;

typedef struct {
    int player;
    int other;
    u8 pad8[0x1c - 0x8];
    int slot;
    int otherSlot;
} Ov020Battle;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x7cc - 0x14];
} UnkPlayer;

extern Ov020Battle gOv020_Battle;
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021c6c50(int player, int slot);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);

int Ov020_CanActivateMagiciansCircle(Ov020Effect *effect) {
    int i;

    if (effect->event != 0x12) {
        return 0;
    }
    if (func_ov020_021c6c50(gOv020_Battle.player, gOv020_Battle.slot) != 0x12) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (data_ov020_0228104c[i & 1].unk10 != 0 && Ov020_CanSpecialSummon(i) != 0 &&
                Ov020_CountFreeMonsterZones(i) != 0) {
            return 1;
        }
    }
    return 0;
}
