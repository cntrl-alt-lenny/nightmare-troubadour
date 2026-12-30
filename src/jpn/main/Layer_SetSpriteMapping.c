extern int data_021869f8;
extern int data_021869fc;

void Layer_SetSpriteMapping(int layer, int mapping) {
    if (layer != 4) {
        if (layer == 9) {
            data_021869fc = mapping;
        }
        return;
    }
    data_021869f8 = mapping;
}
