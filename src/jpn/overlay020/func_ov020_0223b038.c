extern int func_ov020_021c1df0(int player, int cardId);

int func_ov020_0223b038(int player, int cardId) {
    switch (cardId) {
    case 0x15b1:
        if (func_ov020_021c1df0(player, 0x1580) == 0) {
            return 0;
        }
        if (func_ov020_021c1df0(player, 0x15b0) == 0) {
            return 0;
        }
        break;
    case 0x15b4:
        if (func_ov020_021c1df0(player, 0x1580) == 0) {
            return 0;
        }
        if (func_ov020_021c1df0(player, 0x15b0) == 0) {
            return 0;
        }
        if (func_ov020_021c1df0(player, 0x15b3) == 0) {
            return 0;
        }
        break;
    case 0x15f9:
        if (func_ov020_021c1df0(player, 0x1580) == 0) {
            return 0;
        }
        if (func_ov020_021c1df0(player, 0x15b3) == 0) {
            return 0;
        }
        break;
    case 0x15fa:
        if (func_ov020_021c1df0(player, 0x15b0) == 0) {
            return 0;
        }
        if (func_ov020_021c1df0(player, 0x15b3) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}
