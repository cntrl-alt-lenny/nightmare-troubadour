typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u8 pad4[0x10];
    u32 unk14_0 : 8;
    u32 eventPlayer : 1;
    u32 eventSlot : 4;
    u32 unk14_13 : 19;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);

int Ov020_CanActivateHornOfHeaven(Ov020Effect *effect) {
    int player = effect->eventPlayer;
    int slot = effect->eventSlot;

    if (effect->event != 0x1f && effect->event != 0x20 && effect->event != 0x21) {
        return 0;
    }
    if (slot > 10) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    return Ov020_CountTributableMonstersExcept(effect->player,
                                               (u16)((u8)player | ((u8)slot << 8))) != 0;
}
