typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 2;
    u32 unk0_15 : 2;
    u32 unk0_17 : 15;
} UnkCard;

typedef struct {
    u8 pad0[0x414];
    UnkCard unk414[0xee];
} UnkPlayer;

typedef struct {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
} Unk_021ca8b8;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020Node data_ov020_022821f4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021c5168(int player, int gravePlayer, int graveIndex);
extern void func_ov020_022222b8(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForRevivableFusionMaterials(int player, int unused, int copy) {
    int idx;
    Ov020Node *node;
    u32 next = func_ov020_021ca8b8((u8)copy, (u8)((u16)copy >> 8))->unk12;

    if (next == 0) {
        return;
    }
    do {
        node = &data_ov020_022821f4[next];
        next = node->unk6;
        if (node->unk2_0 < 6u && node->unk0 == 0x12e5) {
            idx = func_ov020_021bdd4c(player, node->unk4);
            if (idx >= 0 && func_ov020_021c5168(player, player, idx) &&
                    data_ov020_0228104c[player & 1].unk414[idx].unk0_15 != 0) {
                func_ov020_022222b8(player, 14, idx);
            }
        }
    } while (next != 0);
}
