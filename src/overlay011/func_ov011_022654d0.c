typedef unsigned char u8;

typedef struct {
    u8 pad0[0x100];
    int unk100;
} Ov011_02279a78;

extern char data_ov011_02279b58[];
extern Ov011_02279a78 data_ov011_02279a78;
extern char *strcpy(char *dst, const char *src);

void func_ov011_022654d0(char *dst) {
    strcpy(dst + 1, data_ov011_02279b58);
    dst[0] = data_ov011_02279a78.unk100;
}
