typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern int func_ov020_021c45c8(int player, int cardId);

int func_ov020_02244768(int player) {
    if (data_ov020_02281058[player & 1].unk0 > 6) {
        return 1;
    }
    return func_ov020_021c45c8(player, 0x1387) == 0;
}
