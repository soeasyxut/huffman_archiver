#ifndef ARCHIVE_H
#define ARCHIVE_H
int compress_file(const char* in_path, const char* out_path);
int decompress_file(const char* in_path, const char* out_path);
int compress_multiple_files(int file_cnt, char** files, const char* out);
int decompress_multiple_files(const char* in_path);
#endif

