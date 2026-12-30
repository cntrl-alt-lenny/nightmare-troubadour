typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u8 pad4[0xc];
    u16 unk10;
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
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021c006c(int player, int slot, int cardId, int sourceSlot, int check);
extern int func_ov020_021c0420(int a, int b, int c);
extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_02237dc8(int player) {
    while (data_ov020_0228204c.unk9E8 < 5) {
        int opponent = 1 - player;
        int slot = data_ov020_0228204c.unk9E8 + 5;
        int id = func_ov020_021ca8b8(opponent, slot)->id;
        if (func_ov020_021c4a40(opponent, slot, 0x1286) != 0) {
            int equipped = Ov020_GetEquippedSlot(opponent, slot);
            u8 targetPlayer = equipped;
            u8 targetSlot = (u16)equipped >> 8;
            if (equipped != 0xffff
                    && func_ov020_021ca8b8(opponent, slot)->unk10 == 0
                    && func_ov020_021bcb5c(targetPlayer, targetSlot, opponent, slot) == 10) {
                func_ov020_021ddc08(opponent, id, slot);
                Ov020_DestroySlotBySourceId(opponent, slot, 0, 0);
                if (func_ov020_021c006c(targetPlayer, targetSlot, id, slot, 1) != 0
                        && func_ov020_021c0420(targetPlayer, targetSlot, targetPlayer != opponent) == 0) {
                    Ov020_DestroySlotBySourceId(targetPlayer, targetSlot, targetPlayer != opponent, id);
                }
                func_ov020_021dd8cc(1 - opponent, Ov020_GetSlotAttack(targetPlayer, targetSlot), 1, 0x1286);
                data_ov020_0228204c.unk9E8++;
                return 0;
            }
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
