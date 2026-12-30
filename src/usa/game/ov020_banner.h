#ifndef GAME_OV020_BANNER_H_
#define GAME_OV020_BANNER_H_

typedef struct Ov020Banner {
    int mode, index;
    int step;                    /* frame number for picture and level up */
    int unk0c;
} Ov020Banner;

extern Ov020Banner data_ov020_02280ad0;

#endif /* GAME_OV020_BANNER_H_ */
