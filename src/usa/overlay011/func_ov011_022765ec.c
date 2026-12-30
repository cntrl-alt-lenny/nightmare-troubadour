#include "../game/ov011_work.h"
#include "../game/ov000_object.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02282a40;

extern void *func_02006cbc(const char *path, int mode);
extern int func_ov000_021b7108(Ov000Texture *texture);

void func_ov011_022765ec(void) {
    PathList list = data_ov011_02282a40;
    Ov000Texture **handles = data_ov011_02283124.unk0;
    int i;

    for (i = 0; i < sizeof(list.paths) / sizeof(list.paths[0]); i++) {
        handles[i] = func_ov000_021b75a4(0, func_02006cbc(list.paths[i], 4));
        func_ov000_021b7108(handles[i]);
    }
}
