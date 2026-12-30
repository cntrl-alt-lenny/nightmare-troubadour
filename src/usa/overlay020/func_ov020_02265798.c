#include "../game/scene2d.h"
#include "../game/ov020_board.h"
#include "../game/background_load.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef struct {
    char pad0[0x5a8];
    Ov020BoardLocation links[16];
    int linkCount;
    int unk5cc;
} Ov020BoardMarkers;

extern const char data_ov020_0227cb5c[];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_02265798(Ov020BoardMarkers *self, int player, int area, int linkNumber) {
    GraphicsLoadRequest load;
    Ov020BoardLocation location;
    void *file;
    int linkCount = self->linkCount;

    if (linkNumber - 1 != linkCount) {
        return;
    }
    location.player = player;
    location.area = area;
    location.index = 0;
    location.faceUp = 0;
    location.battlePosition = 0;
    self->links[self->linkCount++] = location;
    self->unk5cc = 16;
    file = func_02006cbc(data_ov020_0227cb5c, 4);
    func_0201b948(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x8f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
    func_0202d568(0x36, -1, 0, 1);
}
