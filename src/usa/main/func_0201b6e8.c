#include "../game/background_load.h"
typedef unsigned short u16;

extern int data_02186af8;
extern int data_02186afc;

int func_0201b6e8(GraphicsLoadRequest *object) {
    switch (object->layer) {
    case 4: return data_02186af8;
    case 9: return data_02186afc;
    }
    return 0;
}
