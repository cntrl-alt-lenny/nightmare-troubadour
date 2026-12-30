extern int data_021883b8;
extern int data_021883bc;

void Layer_SetSpriteMapping(int layer, int mapping) {
    if (layer != 4) {
        if (layer == 9) {
            data_021883bc = mapping;
        }
        return;
    }
    data_021883b8 = mapping;
}
