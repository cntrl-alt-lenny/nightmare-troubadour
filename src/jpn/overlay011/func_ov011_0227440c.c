#include "../game/ov011_work.h"
#include "../game/ov000_object.h"

typedef struct {
    const char *paths[1];
} PathList;

extern const PathList data_ov011_02280860;

extern void *func_02006c8c(const char *path, int mode);
extern int func_ov000_021b7008(Ov000Texture *texture);

void func_ov011_0227440c(void) {
    PathList list = data_ov011_02280860;
    Ov000Texture **handles = data_ov011_02280f44.unk0;
    int i;

    for (i = 0; i < sizeof(list.paths) / sizeof(list.paths[0]); i++) {
        handles[i] = func_ov000_021b74a4(0, func_02006c8c(list.paths[i], 4));
        func_ov000_021b7008(handles[i]);
    }
}
