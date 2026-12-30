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
    u8 pad0[0xc];
    u32 unkc;
    u32 unk10;
    u8 pad14[0x144];
    UnkCard unk158[0x50];
    UnkCard unk298[0x5f];
    u8 pad414[0x3b8];
} UnkPlayer;

extern Unk_Player data_ov020_02281058[];
extern Unk_Player data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];

extern u32 Card_GetType(int id);
extern u32 Card_GetAttribute(int id);
extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForAbyssalDesignator(int player, int unused, int key) {
    u32 i = 0;

    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            int id = data_ov020_0228104c[player & 1].unk158[i].id;

            if ((u8)((u16)key >> 8) == Card_GetType(id) && (u8)key == Card_GetAttribute(id)) {
                func_ov020_022222b8(player, 11, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unkc);
    }
    i = 0;
    if (i < data_ov020_0228105c[player & 1].unk0) {
        do {
            int id = data_ov020_0228104c[player & 1].unk298[i].id;

            if ((u8)((u16)key >> 8) == Card_GetType(id) && (u8)key == Card_GetAttribute(id)) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
