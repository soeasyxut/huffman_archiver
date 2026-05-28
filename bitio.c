#include "bitio.h"
#include <stdlib.h>
struct BitWriter{
    FILE* file;
    uint8_t buf;
    int cnt;
};
BitWriter* bit_writer_init(FILE* f){
    BitWriter* w = (BitWriter*)malloc(sizeof(BitWriter));
    w->file = f;
    w->buf = 0;
    w->cnt = 0;
    return w;
}
void bit_write(BitWriter* w, uint8_t bit){
    w->buf = (w->buf << 1) | (bit & 1);
    w->cnt++;
    if(w->cnt == 8){
        fputc(w->buf, w->file);
        w->buf = 0;
        w->cnt = 0;
    }
}
void bit_writer_free(BitWriter* w){
    if(w->cnt>0){
        w->buf <<= (8 - w->cnt);
        fputc(w->buf, w->file);
    }
    free(w);
}
struct BitReader{
    FILE* file;
    uint8_t buf;
    int cnt;
};
BitReader* bit_reader_init(FILE* f){
    BitReader* r = (BitReader*)malloc(sizeof(BitReader));
    r->file = f;
    r->buf = 0;
    r->cnt = 0;
    return r;
}
uint8_t bit_read(BitReader* r){
    if(r->cnt == 0){
        r->buf = fgetc(r->file);
        r->cnt = 8;
    }
    uint8_t bit = (r->buf >> 7) & 1;
    r->buf <<= 1;
    r->cnt--;
    return bit;
}
void bit_reader_free(BitReader* r){
    free(r);
}

