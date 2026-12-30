#include "game/ov011_work.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_0226bc00;

extern void *func_02006d98(const char *path, int mode);
extern Ov000Texture *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b91b4(Ov000Texture *texture);

void func_ov011_0225f5cc(void) {
    PathList list = data_ov011_0226bc00;
    Ov000Texture **handles = data_ov011_0226c2e4.unk0;
    int i;

    for (i = 0; i < sizeof(list.paths) / sizeof(list.paths[0]); i++) {
        handles[i] = func_ov000_021b9650(0, func_02006d98(list.paths[i], 4));
        func_ov000_021b91b4(handles[i]);
    }
}
