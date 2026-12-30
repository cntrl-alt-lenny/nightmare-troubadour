#ifndef GAME_RUNTIME_STRING_H_
#define GAME_RUNTIME_STRING_H_

extern void Runtime_FillBytes(unsigned char *dst, int value, unsigned int size);
extern int mbtowc(unsigned short *dst, const char *src, unsigned int length);

#endif /* GAME_RUNTIME_STRING_H_ */
