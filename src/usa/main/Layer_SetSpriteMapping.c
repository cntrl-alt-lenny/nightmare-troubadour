extern int data_02186af8;
extern int data_02186afc;

void Layer_SetSpriteMapping(int layer, int mapping) {
    if (layer != 4) {
        if (layer == 9) {
            data_02186afc = mapping;
        }
        return;
    }
    data_02186af8 = mapping;
}
