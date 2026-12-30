typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
} Ov020Effect;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);

int Ov020_HasChosenSlot(Ov020Effect *effect, int player, int slot) {
    int i;

    for (i = 0; i < effect->choiceCount; i++) {
        if ((u16)((u8)player | ((u8)slot << 8)) == Ov020_GetTargetSlot(effect, i)) {
            return 1;
        }
    }
    return 0;
}
