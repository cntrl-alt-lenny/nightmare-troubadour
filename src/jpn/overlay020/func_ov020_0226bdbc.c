#include "../game/ov020_status.h"
#include "../game/background_load.h"
#include "../game/ov020_duel_info.h"

typedef struct {
    const char *name[6];
} NameTable;

extern const NameTable data_ov020_0227cd3c;
extern const char data_ov020_0227ce34[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_0226bdbc(Ov020DuelStatus *self, int index) {
    NameTable names;
    char path[32];
    GraphicsLoadRequest load;
    int player;
    void *file;

    if (self->visible == 0) {
        return;
    }
    player = self->turnPlayer;
    if (player < 0) {
        return;
    }
    if (index == 7) {
        return;
    }
    names = data_ov020_0227cd3c;
    OS_SPrintf(path, data_ov020_0227ce34, names.name[index],
            player == (gOv020_DuelInfo.localPlayer ^ 1));
    file = func_02006c8c(path, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = 0x3580;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
}
