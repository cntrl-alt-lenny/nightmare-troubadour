#ifndef GAME_PACKET_QUEUE_H_
#define GAME_PACKET_QUEUE_H_

typedef void *(*Allocate)(int, int);
typedef void (*Release)(void *);

typedef struct PacketQueue {
    unsigned int head, tail, size;
    unsigned char *buffer;
    Allocate allocate;
    Release release;
} PacketQueue;

#endif /* GAME_PACKET_QUEUE_H_ */
