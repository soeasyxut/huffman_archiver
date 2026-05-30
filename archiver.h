#ifndef ARCHIVER_H
#define ARCHIVER_H
#include "huffman.h"
#include "bitio.h"
int compress_file(const char* in_path, const char* out_path);
int decompress_file(const char* in_path, const char* out_path);
int compress_multiple_files(int file_cnt, char** files, const char* out_path);
int decompress_multiple_files(const char* in_path, const char* out_path);
#endif

