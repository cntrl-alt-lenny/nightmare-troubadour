typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern u32 Card_GetIcon(int id);

int Ov020_AiShouldRemoveOpposingBackRow(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (Card_GetIcon(previous->id)) {
    case 2:
    case 3:
    case 4:
        return 1;
    }
    return 0;
}
