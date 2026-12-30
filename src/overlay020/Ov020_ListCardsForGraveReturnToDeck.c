typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x7b4];
} UnkPlayer;

extern Unk_Player data_ov020_02281060[];
extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForGraveReturnToDeck(int player) {
    u32 i = 0;

    if (data_ov020_02281060[player & 1].unk0 > i) {
        do {
            func_ov020_022222b8(player, 14, i);
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk14);
    }
}
