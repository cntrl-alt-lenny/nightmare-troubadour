typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} Ov020EventDetail;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 choiceOK : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 trapsProtected : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u8 pad6[0xe];
    Ov020EventDetail detail;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDestroyOnActivationRecheck(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player
                        + (func_ov020_021ca8b8(effect->player, effect->slot)->index << 1)) {
        return 0;
    }
    if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_RunCanActivateTest(effect, previous) == 0) {
        return 0;
    }
    Ov020_DestroySlot(effect, effect->detail.player, effect->detail.slot);
    return 0;
}
