/* ov020 0x02215640, Ov020_ResolvePikerusSecondSight. 1.2 keeps the order of `==` in its `cmp`; 2.0 gives the
 * same code for both. */
typedef unsigned short u16;
typedef struct { u16 id, player : 1; } Effect;
extern struct { char pad[0x9b0]; unsigned int turnPlayer; } data_ov020_0228204c;
extern void func_ov020_021daed4(int player, int id, u16 value, int x);

int Ov020_ResolvePikerusSecondSight(Effect *self) {
#ifndef OTHER
    unsigned char countdown = (self->player == data_ov020_0228204c.turnPlayer) + 2;
#else
    unsigned char countdown = (data_ov020_0228204c.turnPlayer == self->player) + 2;
#endif
    func_ov020_021daed4(1 - self->player, self->id, (u16)((countdown << 4) | 1), 0);
    return 0;
}
