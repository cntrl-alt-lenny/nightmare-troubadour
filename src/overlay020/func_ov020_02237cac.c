typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_QueueGainLifePoints(int side, int amount);

int func_ov020_02237cac(int player) {
    while (data_ov020_0228204c.unk9E8 < 5) {
        int slot = data_ov020_0228204c.unk9E8 + 5;
        int id = func_ov020_021ca8b8(1 - player, slot)->id;
        if (func_ov020_021c4a40(1 - player, slot, 0x1370) != 0) {
            int equipped = Ov020_GetEquippedSlot(1 - player, slot);
            int targetPlayer = (u8)equipped;
            int targetSlot = (u8)((u16)equipped >> 8);
            if (equipped != 0xffff
                    && func_ov020_021bcb5c(targetPlayer, targetSlot, 1 - player, slot) == 10) {
                int amount;
                func_ov020_021ddc08(1 - player, id, slot);
                amount = (Ov020_GetSlotAttack(targetPlayer, targetSlot) + 1) >> 1;
                Ov020_QueueGainLifePoints(1 - player, amount);
                data_ov020_0228204c.unk9E8++;
                return 0;
            }
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
