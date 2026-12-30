typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int startState;
} UnkState;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xa2c];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern int gOv020_PlayerTypes[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224e1c8(int player, int count, int fitsSlot);
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int Ov020_StartSelectAndSendSlot(Ov020Effect *effect) {
    switch (data_ov020_02280274.startState) {
    case 0:
        func_ov020_021b8a00(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, 1, (int)Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.startState++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc() != 0) {
            int player = data_ov020_0228204c.selectedPlayer;
            int slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;

            effect->targets[1] = func_ov020_021ca8b8(player, slot)->unk0;
            Ov020_SendSlotToGrave(effect, player, slot);
            return 1;
        }
        data_ov020_02280274.startState--;
        return 0;
    default:
        return 1;
    }
}
