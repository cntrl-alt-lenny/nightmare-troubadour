typedef unsigned char u8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player data_ov020_02281050[];
extern Unk_Player data_ov020_02281054[];

int func_ov020_021be5ec(int player) {
    int index = data_ov020_02281050[player & 1].unk0++;

    if ((unsigned int)data_ov020_02281050[player & 1].unk0 >= 0x80) {
        data_ov020_02281050[player & 1].unk0 = data_ov020_02281054[player & 1].unk0 + 2;
    }
    return index;
}
