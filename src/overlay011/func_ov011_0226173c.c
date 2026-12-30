typedef unsigned char u8;
typedef signed short s16;

typedef struct {
    u8 pad0[0xea];
    s16 unkea;
} Ov011_0227996c;

typedef struct {
    u8 pad0[0xc9ea];
    s16 unkc9ea;
} Ov011_0226d06c;

extern char data_ov011_02279324[];
extern Ov011_0226d06c data_ov011_0226d06c;
extern Ov011_0227996c data_ov011_0227996c;

extern int func_ov000_021b6bc8(void *);

void func_ov011_0226173c(void) {
    Ov011_0226d06c *data = &data_ov011_0226d06c;
    char *list = data_ov011_02279324;

    if (data_ov011_0227996c.unkea < func_ov000_021b6bc8(list)) {
        data->unkc9ea = func_ov000_021b6bc8(list);
    } else if (data->unkc9ea >= func_ov000_021b6bc8(list) + 4) {
        data->unkc9ea = func_ov000_021b6bc8(list) + 3;
    }
}
