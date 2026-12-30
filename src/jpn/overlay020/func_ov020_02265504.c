#include "../game/scene2d.h"
#include "../game/ov020_board.h"
#include "../game/background_load.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

typedef struct {
    char pad0[0x5a8];
    Ov020BoardLocation links[16];
    int linkCount;
    int unk5cc;
} Ov020BoardMarkers;

extern const char data_ov020_0227c8bc[];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_02265504(Ov020BoardMarkers *self, int player, int area, int linkNumber) {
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
    file = func_02006c8c(data_ov020_0227c8bc, 4);
    func_0201b900(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x8f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
    func_0202d528(0x36, -1, 0, 1);
}
