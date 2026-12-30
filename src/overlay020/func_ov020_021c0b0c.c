typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int func_ov020_021c1150(int player, int slot);
extern int func_ov020_021bce40(int player, int slot, int sourceId);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_HasFaceUpToonWorld(int arg);
extern int func_ov020_021c30f0(int player);
extern int func_ov020_021c303c(int player);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c2d98(int cardId);
extern int Ov020_CountMonstersWithFilters(int player, int faceUpOnly, int attackOnly);

int func_ov020_021c0b0c(int player, int slot) {
    int i;
    int ok;

    if (func_ov020_021c1150(player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021bce40(player, slot, 0x1561) != 0) {
        return 2;
    }
    if (func_ov020_021bce40(player, slot, 0x1852) != 0) {
        return 2;
    }
    if (Ov020_SlotHasEffect(player, 11, 0x17fd) != 0) {
        return 2;
    }
    if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
        (func_ov020_021ca8b8(player, slot)->unkC &
         ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
        switch (func_ov020_021ca8b8(player, slot)->unk0) {
        case 0x14fe:
            return 2;
        case 0x1129:
        case 0x1133:
        case 0x1134:
        case 0x114c:
        case 0x118e:
        case 0x1221:
        case 0x13b2:
        case 0x13b3:
        case 0x1597:
        case 0x1598:
            return 1;
        case 0x1563:
        case 0x1564:
        case 0x1565:
        case 0x1566:
            if (Ov020_HasFaceUpToonWorld(player) == 0) {
                break;
            }
            /* fall through */
        case 0x127d:
        case 0x127e:
        case 0x127f:
        case 0x12a5:
        case 0x154a:
            if (func_ov020_021c30f0(1 - player) == 0) {
                return 1;
            }
            break;
        case 0x1295:
            if (Ov020_SlotHasEffect(player, slot, 0x1295) != 0) {
                return 1;
            }
            break;
        case 0x138b:
            if (func_ov020_021c303c(1 - player) != 0) {
                return 1;
            }
            break;
        case 0x15ba:
            ok = 1;
            for (i = 0; i <= 4; i++) {
                if (func_ov020_021ca8b8(1 - player, i)->unk0 != 0) {
                    if (func_ov020_021ca8b8(1 - player, i)->unkC == 0 ||
                        Ov020_GetSlotAttack(1 - player, i) < 1600) {
                        ok = 0;
                        break;
                    }
                }
            }
            if (ok) {
                return 1;
            }
            break;
        case 0x1705:
            if (func_ov020_021c2d98(0x10f4) != 0) {
                return 1;
            }
            break;
        case 0x1701:
            if (Ov020_CountMonstersWithFilters(1 - player, 0, 1) == 0) {
                return 1;
            }
            break;
        }
    }
    if (Ov020_SlotHasEffect(player, slot, 0x13ab) != 0) {
        return 1;
    }
    if (Ov020_SlotHasEffect(player, slot, 0x16a3) != 0) {
        return 1;
    }
    if (Ov020_SlotHasEffect(player, slot, 0x17aa) != 0) {
        return 1;
    }
    if (Ov020_SlotHasEffect(player, slot, 0x1893) != 0) {
        return 1;
    }
    if (func_ov020_021bce40(player, slot, 0x1759) != 0) {
        return 1;
    }
    if (func_ov020_021bce40(player, slot, 0x165d) != 0) {
        return 1;
    }
    return 0;
}
