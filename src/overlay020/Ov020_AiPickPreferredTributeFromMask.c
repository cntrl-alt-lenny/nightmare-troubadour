typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int func_ov020_022503c0(int player, u32 mask, int unk2);
extern int func_ov020_0224ffac(int player, u32 mask, int arg2);

/* The second parameter is not used. */
int Ov020_AiPickPreferredTributeFromMask(int player, int unused, u32 mask) {
    int slot;
    int opponent = 1 - player;

    slot = func_ov020_022503c0(opponent, mask, 0);
    if (slot >= 0) {
        return (u16)((u8)opponent | ((u8)slot << 8));
    }
    slot = func_ov020_0224ffac(player, mask, 1);
    if (slot >= 0) {
        return (u16)((u8)player | ((u8)slot << 8));
    } else {
        return -1;
    }
}
