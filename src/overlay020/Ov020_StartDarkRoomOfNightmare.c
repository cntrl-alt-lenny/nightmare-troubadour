typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 pad4[2];
    u16 targets[2];
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021da788(int player, int slot, int flag, int value);
extern void func_ov020_021d3e44(int player, int slot, int value);

int Ov020_StartDarkRoomOfNightmare(Ov020Effect *effect) {
    effect->targets[0] = func_ov020_021ca8b8(effect->player, effect->slot)->unk10;
    func_ov020_021da788(effect->player, effect->slot, 4, 0);
    func_ov020_021d3e44(effect->player, effect->slot, 0);
    return 1;
}
