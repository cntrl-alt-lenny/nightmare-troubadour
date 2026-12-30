typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    u8 pad10[0x38 - 0x10];
    Unk_021ca8b8 unk38[12];
    u8 pad158[0x7cc - 0x158];
} UnkPlayer;

typedef struct {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
} Ov020CardList;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020CardList gOv020_CardList;
extern Ov020Node data_ov020_022821f4[];

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_ReadPuzzleLine(char *line, int capacity, char **script);
extern int func_ov020_021b8d84(char *line);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

/* Variadic: the original spills r0-r3 on entry. */
void func_ov020_021b8a44(char *script, ...) {
    char line[256];
    int player;
    int slot;
    Ov020Node *node;
    u32 i;

    data_ov020_0228104c[0].unk0 = 8000;
    data_ov020_0228104c[1].unk0 = 8000;
    data_ov020_0228104c[0].unk4 = 1;
    data_ov020_0228104c[1].unk4 = 1;
    Ov020_QueueCommand(1, 0, 0, 0);
    while (Ov020_ReadPuzzleLine(line, sizeof(line), &script)) {
        if (func_ov020_021b8d84(line)) {
            break;
        }
    }
    data_ov020_0228104c[0].unk8 = data_ov020_0228104c[0].unk4 - 1;
    data_ov020_0228104c[1].unk8 = data_ov020_0228104c[1].unk4 - 1;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 10; slot++) {
            int id = func_ov020_021ca8b8(player, slot)->unk0;
            if (id) {
                func_ov020_021ca8b8(player, slot)->unk0 = 0;
                Ov020_QueueCommand((player ? 0x8000 : 0) | 0x72, slot & 0xff, id,
                        func_ov020_021ca8b8(player, slot)->unkC
                                + func_ov020_021ca8b8(player, slot)->unk8 * 10);
            }
        }
    }
    for (i = 0; i < gOv020_CardList.unkC; i++) {
        node = &data_ov020_022821f4[i + 1];
        Ov020_QueueCommand(((node->unk4 & 0xff) ? 0x8000 : 0) | 0x35,
                (u8)(node->unk4 >> 8) | (node->unk2_0 << 4), node->unk0, 0);
        node->unk2_0 = 0;
    }
    gOv020_CardList.unkC = 0;
    Ov020_QueueCommand(0x53, 0, data_ov020_0228104c[0].unkC, 0);
    Ov020_QueueCommand(0x8053, 0, data_ov020_0228104c[1].unkC, 0);
    data_ov020_0228104c[0].unkC = 0;
    data_ov020_0228104c[1].unkC = 0;
    Ov020_StartScreenCommand(0xd, 0, data_ov020_0228104c[0].unk0, 0);
    Ov020_StartScreenCommand(0xd, 1, data_ov020_0228104c[1].unk0, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xd, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xd, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xc, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xc, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xe, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xe, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xf, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xf, 0);
}
