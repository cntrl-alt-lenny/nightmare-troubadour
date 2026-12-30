typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 pad4[4];
    u16 unkC;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x158];
    Unk_Card hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_021fbca4(int player, int slot, int index);
extern void func_ov020_0224dcf4(int player, int id, int (*filter)(int player, int slot, int index));
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d520c(int player, int handIndex);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int func_ov020_021c6078(int player, int copy);

int Ov020_StartChooseAndDiscardHandCard(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.startState) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x29);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, 2, func_ov020_021fbca4);
        } else {
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc() != 0) {
            int player = data_ov020_0228204c.selectedPlayer;
            int index = data_ov020_0228204c.selectedIndex;

            func_ov020_021d520c(player, index);
            switch (effect->id) {
            case 0x1727:
                Ov020_StartMarkOncePerTurn(effect, previous);
                break;
            case 0x18cb:
                effect->unkC = func_ov020_021c6078(player,
                        data_ov020_0228104c[player & 1].hand[index].player +
                        data_ov020_0228104c[player & 1].hand[index].index * 2);
                break;
            }
            return 1;
        }
        data_ov020_02280274.startState--;
        return 0;
    default:
        return 0;
    }
}
