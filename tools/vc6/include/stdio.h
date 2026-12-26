#ifndef _STDIO_H
#define _STDIO_H
#include <stddef.h>
#include <stdarg.h>
struct _iobuf { char *_ptr; int _cnt; char *_base; int _flag; int _file; int _charbuf; int _bufsiz; char *_tmpfname; };
typedef struct _iobuf FILE;
typedef long fpos_t;
extern FILE _iob[];
#define stdin (&_iob[0])
#define stdout (&_iob[1])
#define stderr (&_iob[2])
#define EOF (-1)
#define SEEK_CUR 1
#define SEEK_END 2
#define SEEK_SET 0
#define BUFSIZ 512
#define FILENAME_MAX 260
int __cdecl _filbuf(FILE *);
int __cdecl _flsbuf(int, FILE *);
FILE *__cdecl fopen(const char *, const char *);
FILE *__cdecl _fdopen(int, const char *);
int __cdecl fclose(FILE *);
int __cdecl fflush(FILE *);
size_t __cdecl fread(void *, size_t, size_t, FILE *);
size_t __cdecl fwrite(const void *, size_t, size_t, FILE *);
int __cdecl fseek(FILE *, long, int);
long __cdecl ftell(FILE *);
void __cdecl rewind(FILE *);
int __cdecl fgetc(FILE *);
int __cdecl fputc(int, FILE *);
int __cdecl fputs(const char *, FILE *);
char *__cdecl fgets(char *, int, FILE *);
int __cdecl ferror(FILE *);
int __cdecl feof(FILE *);
void __cdecl clearerr(FILE *);
int __cdecl printf(const char *, ...);
int __cdecl fprintf(FILE *, const char *, ...);
int __cdecl sprintf(char *, const char *, ...);
int __cdecl _snprintf(char *, size_t, const char *, ...);
int __cdecl vfprintf(FILE *, const char *, va_list);
int __cdecl vsprintf(char *, const char *, va_list);
int __cdecl _vsnprintf(char *, size_t, const char *, va_list);
int __cdecl sscanf(const char *, const char *, ...);
int __cdecl remove(const char *);
void __cdecl perror(const char *);
int __cdecl _fileno(FILE *);
#define fileno _fileno
#define fdopen _fdopen
#define getc(_s) (--(_s)->_cnt >= 0 ? 0xff & *(_s)->_ptr++ : _filbuf(_s))
#define putc(_c,_s) (--(_s)->_cnt >= 0 ? 0xff & (*(_s)->_ptr++ = (char)(_c)) : _flsbuf((_c),(_s)))
#define getchar() getc(stdin)
#define putchar(_c) putc((_c),stdout)
#endif
