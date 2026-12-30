typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[0x19d];
} UnkPlayer;

typedef int (*Filter)(int player, int slot, int index);

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_0224fd68(int player, Filter filter);
extern int func_ov020_02246d1c(int player, int level, int cardId);
/* Called as a Filter, so it gets three arguments, though it uses none of them. */
extern int func_ov020_02244760(int player, int slot, int index);

int Ov020_AiHasDiscardCandidate(int player) {
    int index = func_ov020_0224fd68(player, func_ov020_02244760);

    if (index < 0) {
        return 0;
    }
    return func_ov020_02246d1c(player, 1, (u16)data_ov020_0228104c[player & 1].unk158[index].id) == 0;
}
