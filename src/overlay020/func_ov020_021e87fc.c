typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

extern u16 func_ov020_021bc6d8(int player, int slot, int requireActive);

int func_ov020_021e87fc(Ov020Effect *effect, int player, int slot) {
    int key = func_ov020_021bc6d8(player, slot, 1);

    if (key == 0xffff || key == (u16)((u8)effect->player | ((u8)effect->slot << 8))) {
        return 1;
    }
    return 0;
}
