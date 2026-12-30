typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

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
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Card_GetFlipKind(int id);
extern int func_ov020_021c27a8(int player, int slot);

int func_ov020_0224c5f8(Ov020Effect *effect) {
    int i;

    for (i = 0; i <= 4; i++) {
        if (Card_GetFlipKind(Ov020_GetSlot(effect->player, i)->unk0) != 0 &&
                Ov020_GetSlot(effect->player, i)->unkC != 0) {
            if (data_ov020_0228204c.unk9b0 != effect->player ||
                    func_ov020_021c27a8(effect->player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
