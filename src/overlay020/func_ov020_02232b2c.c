typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0_0 : 2;
    u16 unk0_2 : 14;
} Unk_02281ff4;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
    u8 pad24[0xd0 - 0x24];
    u32 attackerCopy;
    u32 attackerCount;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_02281ff4 data_ov020_02281ff4[];
extern u32 data_ov020_0227f9f8[];
extern u32 data_ov020_0227fa0c[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_02232b2c(void) {
    u32 copy = gOv020_Battle.attackerCopy;
    int target;

    if (copy != func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->player +
                    (func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->index << 1) ||
        gOv020_Battle.attackerCount != data_ov020_02281ff4[copy].unk0_0) {
        return 1;
    }
    if (gOv020_Battle.direct == 0) {
        target = gOv020_Battle.otherSlot;
        copy = data_ov020_0227f9f8[target];
        if (copy != func_ov020_021ca8b8(gOv020_Battle.other, target)->player +
                        (func_ov020_021ca8b8(gOv020_Battle.other, target)->index << 1) ||
            data_ov020_0227fa0c[gOv020_Battle.otherSlot] != data_ov020_02281ff4[copy].unk0_0) {
            return 1;
        }
    }
    return 0;
}
