typedef struct {
    char pad0[0xf98];
    unsigned int unkF98;
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021dad1c(int reversed);

int func_ov020_02228e3c(void) {
    int reversed = Ov020_CountActiveCards(0x1510) > 0;

    if (reversed == ((data_ov020_0228104c[0].unkF98 >> 2) & 1)) {
        return 0;
    }
    func_ov020_021dad1c(reversed);
    return 1;
}
