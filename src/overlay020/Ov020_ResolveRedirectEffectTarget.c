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
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_ResolveRedirectEffectTarget(Ov020Effect *effect, Ov020Effect *previous) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        if (func_ov020_021ca8b8((u8)target, (u8)((u16)target >> 8))->unk0 != 0) {
            previous->targets[0] = effect->targets[0];
        }
    }
    return 0;
}
