typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
} Ov020Effect;

extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);

int func_ov020_02210158(Ov020Effect *self) {
    Ov020_SendDeckTopToGrave(1 - self->player, 1, 1);
    return 0;
}
