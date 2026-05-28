#ifndef BITIO_H
#define BITIO_H
#include <stdio.h>
#include <stdint.h> 
typedef struct BitWriter BitWriter;
typedef struct BitReader BitReader;
BitWriter* bit_writer_init(FILE* f);
void bit_write(BitWriter* w, uint8_t bit);
void bit_writer_free(BitWriter* w);
BitReader* bit_reader_init(FILE* f);
uint8_t bit_read(BitReader* r);
void bit_reader_free(BitReader* r);
#endif

