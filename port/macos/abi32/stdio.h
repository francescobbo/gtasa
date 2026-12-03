#pragma once
#include <stddef.h>
#include <stdarg.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct _iobuf { void* _p; } FILE;
typedef long fpos_t;
FILE* fopen(const char*, const char*);
int fclose(FILE*);
size_t fread(void*, size_t, size_t, FILE*);
size_t fwrite(const void*, size_t, size_t, FILE*);
int fseek(FILE*, long, int);
long ftell(FILE*);
int fflush(FILE*);
int fgetc(FILE*);
char* fgets(char*, int, FILE*);
int fputs(const char*, FILE*);
int feof(FILE*);
int ferror(FILE*);
int getc(FILE*);
int putc(int, FILE*);
int printf(const char*, ...);
int fprintf(FILE*, const char*, ...);
int sprintf(char*, const char*, ...);
int _snprintf(char*, size_t, const char*, ...);
int vsprintf(char*, const char*, va_list);
int _vsnprintf(char*, size_t, const char*, va_list);
int sscanf(const char*, const char*, ...);
int remove(const char*);
int rename(const char*, const char*);
int swprintf(wchar_t*, const wchar_t*, ...);
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define EOF (-1)
#ifdef __cplusplus
}
#endif
