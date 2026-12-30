typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);

int Ov020_CanActivateMagiciansUnite(Ov020Effect *effect) {
    int i;
    int count = 0;

    if (data_ov020_0228204c.unk9B8 != 2) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (func_ov020_021ca8b8(effect->player, i)->id != 0 && func_ov020_021ca8b8(effect->player, i)->unkC != 0 &&
                func_ov020_021ca8b8(effect->player, i)->unk8 == 0 && func_ov020_021c6c50(effect->player, i) == 0x12) {
            count++;
        }
    }
    return count >= 2;
}
