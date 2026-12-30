typedef unsigned char u8;

typedef struct {
    u8 pad0[0x100];
    int unk100;
} UnkStruct_02279a78;

extern char *strcpy(char *dst, const char *src);
extern char data_ov011_02279b58[];
extern UnkStruct_02279a78 data_ov011_02279a78;

void func_ov011_02265500(u8 *param) {
    strcpy(data_ov011_02279b58, (const char *)(param + 1));
    data_ov011_02279a78.unk100 = param[0];
}
