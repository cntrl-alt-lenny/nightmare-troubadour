typedef struct {
    char pad0[0x60];
    int unk60;
} Unk021bb7d0;

extern int data_ov004_021be694[];
extern const char data_ov004_021becc0[];
extern char data_ov004_021beda4[];

extern char *GameText_Get(int id);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov004_021bd1dc(void *self, char *text, int arg);

int func_ov004_021bb7d0(Unk021bb7d0 *self, int arg) {
    char text[0x40];

    sprintf(text, data_ov004_021becc0, self->unk60 + 1,
            GameText_Get(data_ov004_021be694[self->unk60] + 0x32b));
    func_ov004_021bd1dc(data_ov004_021beda4, text, arg);
    return 1;
}
