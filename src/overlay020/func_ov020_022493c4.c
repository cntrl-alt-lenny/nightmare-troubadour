typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x24];
    int unk24[5];
    u8 pad38[4];
    int unk3C;
    int unk40;
    u8 pad44[0xc];
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
} Ov020AiState;

extern Ov020AiState data_ov020_0227f858;
extern int data_ov020_0227f890[10];

extern int func_ov020_021c2248(int player, int slot, int mode);
extern int Ov020_GetSlotAttack(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_022496a8(int player, int attackerSlot, int checkCost, int *attack, int mandatory);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);

int func_ov020_022493c4(int player, int mandatory) {
    int slots[5];
    int attack[10];
    int forced[10];
    int count = 0;
    int attacker;
    int forcedAttacker;
    int best;
    u32 score;
    u32 bestScore;
    int i;
    int j;
    int value;
    int rank;
    int slot;

    data_ov020_0227f858.unk40 = 0;
    data_ov020_0227f858.unk3C = 0;
    data_ov020_0227f858.unk58 = 0;
    data_ov020_0227f858.unk5C = 0;
    data_ov020_0227f858.unk50 = 0;
    data_ov020_0227f858.unk54 = 0;

    for (i = 0; i < 5; i++) {
        if (func_ov020_021c2248(player, i, 1) != 0) {
            slots[count] = i;
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }

    for (i = 0; i < count - 1; i++) {
        best = i;
        bestScore = 0xffffffff;
        for (j = i; j < count; j++) {
            slot = slots[j];
            value = Ov020_GetSlotAttack(player, slot);
            rank = 2;
            switch (func_ov020_021ca8b8(player, slot)->unk0) {
            case 0x147d:
            case 0x1641:
                rank--;
                break;
            case 0x11cd:
            case 0x128f:
            case 0x12a0:
                rank++;
                break;
            }
            score = (u16)value | ((u16)rank << 16);
            if (score < bestScore) {
                bestScore = score;
                best = j;
            }
        }
        slot = slots[i];
        slots[i] = slots[best];
        slots[best] = slot;
    }

    for (i = 0; i < count; i++) {
        attacker = slots[i];
        Ov020_GetSlotAttack(player, attacker);
        if (func_ov020_022496a8(player, attacker, 1, attack, 0) != 0) {
            Ov020_CopyDuelBytes(data_ov020_0227f890, attack, sizeof(attack));
            data_ov020_0227f858.unk40 = 1;
            return 1;
        }
    }

    if (mandatory != 0) {
        for (i = count - 1; i >= 0; i--) {
            forcedAttacker = slots[i];
            Ov020_GetSlotAttack(player, forcedAttacker);
            if (func_ov020_022496a8(player, forcedAttacker, 1, forced, 1) != 0) {
                Ov020_CopyDuelBytes(data_ov020_0227f890, forced, sizeof(forced));
                data_ov020_0227f858.unk40 = 1;
                return 1;
            }
        }
    }
    return 0;
}
