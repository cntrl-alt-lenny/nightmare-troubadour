typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int func_ov020_0224e244(int player, u32 mask, int arg2);
extern int func_ov020_0224de30(int player, u32 mask, int arg2);

/* Try the opponent first. A successful result packs the slot above the player byte. */
int Ov020_AiPickFallbackTributeFromMask(int player, int forSummon, u32 mask) {
    int opponent = 1 - player;
    int slot = func_ov020_0224e244(opponent, mask, 0);

    if (slot >= 0) {
        return (u16)((u8)opponent | ((u8)slot << 8));
    }
    slot = func_ov020_0224de30(player, mask, 0);
    if (slot >= 0) {
        return (u16)((u8)player | ((u8)slot << 8));
    }
    return -1;
}
