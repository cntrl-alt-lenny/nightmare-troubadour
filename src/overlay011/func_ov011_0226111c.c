typedef struct {
    char pad0[0xc9ea];
    short unkc9ea;
    short unkc9ec;
} Ov011_0226d06c;

typedef struct {
    char pad0[0xea];
    short unkea;
} Ov011_0227996c;

extern char data_ov011_02279324[];
extern Ov011_0226d06c data_ov011_0226d06c;
extern Ov011_0227996c data_ov011_0227996c;
extern int func_ov000_021b6bc8(void *);

void func_ov011_0226111c(void)
{
    char *list = data_ov011_02279324;
    Ov011_0226d06c *work = &data_ov011_0226d06c;

    if (data_ov011_0227996c.unkea < func_ov000_021b6bc8(list)) {
        work->unkc9ea = func_ov000_021b6bc8(list);
        work->unkc9ec = 0;
    } else if (work->unkc9ea >= func_ov000_021b6bc8(list) + 5) {
        work->unkc9ea = func_ov000_021b6bc8(list) + 4;
        work->unkc9ec = 0;
    }
}
