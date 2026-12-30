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
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToon(int id);
extern int func_ov020_021c6c60(int player, int slot);
extern int func_ov020_021bcadc(int player, int sourceId);

int Ov020_CanActivateToonDefense(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous != 0 && previous->id == effect->id) {
        return 0;
    }
    if (effect->event == 0x12) {
        int target = gOv020_Battle.other;
        int slot = gOv020_Battle.otherSlot;

        if (target == effect->player && gOv020_Battle.unk8 == 0) {
            if (Card_IsToon(func_ov020_021ca8b8(target, slot)->unk0) != 0 &&
                    func_ov020_021ca8b8(target, slot)->unkC != 0 &&
                    func_ov020_021c6c60(target, slot) <= 4 &&
                    func_ov020_021bcadc(target, 0x1318) == 0) {
                return 2;
            }
        }
    }
    return effect->category == 0 ? 1 : 0;
}
