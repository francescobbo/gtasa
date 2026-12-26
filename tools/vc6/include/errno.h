#ifndef _ERRNO_H
#define _ERRNO_H
int *__cdecl _errno(void);
#define errno (*_errno())
#endif
