typedef unsigned short u16;
typedef unsigned int u32;

extern u32 Ov020_FindCard(u32 copy);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);

int Ov020_GetCopyCardId(int copy) {
    u32 place = Ov020_FindCard(copy);

    if (place == 0x1000) {
        return 0;
    }
    {
        u16 lo = (u16)place;
        int slot = (lo >> 8) & 0xff;
        u16 index = (u16)(place >> 16);
        int player = place & 0xff;

        return Ov020_GetRawCardIdAt(player, slot, index);
    }
}
