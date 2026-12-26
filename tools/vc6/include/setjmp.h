#ifndef _SETJMP_H
#define _SETJMP_H
#define _JBLEN 16
typedef int jmp_buf[_JBLEN];
int __cdecl _setjmp(jmp_buf);
#define setjmp _setjmp
__declspec(noreturn) void __cdecl longjmp(jmp_buf, int);
#endif
