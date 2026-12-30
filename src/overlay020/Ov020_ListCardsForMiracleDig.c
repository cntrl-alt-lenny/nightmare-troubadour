typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1c;
    u8 pad20[0x570];
    UnkCard unk590[1];
    u8 pad594[0x178];
    u16 unk70c[1];
    u8 pad70e[0xbe];
} UnkPlayer;

extern Unk_Player data_ov020_02281068[];
extern UnkPlayer data_ov020_0228104c[];

extern int Card_IsMonster(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForMiracleDig(int player) {
    u32 i = 0;

    if (data_ov020_02281068[player & 1].unk0 > i) {
        do {
            if (Card_IsMonster(data_ov020_0228104c[player & 1].unk590[i].id) != 0 &&
                (data_ov020_0228104c[player & 1].unk70c[i] & 0xff) != 0x80) {
                func_ov020_022222b8(player, 15, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk1c);
    }
}
