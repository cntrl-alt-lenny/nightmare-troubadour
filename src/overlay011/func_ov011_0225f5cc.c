typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_0226bc00;
extern int data_ov011_0226c2e4[];

extern void *func_02006d98(const char *path, int mode);
extern int func_ov000_021b9650(int unk0, void *file);
extern void func_ov000_021b91b4(int *);

void func_ov011_0225f5cc(void) {
    PathList list = data_ov011_0226bc00;
    int *handles = data_ov011_0226c2e4;
    int i;

    for (i = 0; i < sizeof(list.paths) / sizeof(list.paths[0]); i++) {
        handles[i] = func_ov000_021b9650(0, func_02006d98(list.paths[i], 4));
        func_ov000_021b91b4((int *)handles[i]);
    }
}
