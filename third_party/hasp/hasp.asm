; hasp.asm
; Aladdin HASP dongle API, linked into the game and never called: its assembly part, original
; 0x401fbb-0x403d5f (.text) and the PE section _TEXT_HA (0xd2a000, 68226 bytes). The MD5 code before it
; (0x401000-0x401fba) is md5.c. Reconstructed from the machine code (tools/masmgen.py); assembles to the
; same bytes with MASM 6.15.8803 (./ml6). See GTA.md: what is known, what is a guess.
; 
; The code has no linker pad from start to end: hand-written assembly and compiler output alternate in it
; (MD5 unoptimized, the cipher optimized), and a data table sits between two routines. The compiler output
; came in as assembly listings (cl /Fa); the cipher and codec routines here are still such output as
; machine code, not yet C. The names are ours, by behaviour, except `hasp` (the public API name) and the
; MD5 names (RSA reference code). `_HaspAsm_<addr>` / `_HaspData_<addr>` are placeholders.
; `_HaspApi_<Name>` is the pointer that GetProcAddress(<Name>) fills; `_HaspOs_<Name>` is the wrapper
; that calls it.

        .386

EXTERN  _GetModuleHandleA@4:NEAR
EXTERN  _GetProcAddress@8:NEAR
EXTERN  _HaspEmptyStdcall1@4:NEAR
EXTERN  _LoadLibraryA@4:NEAR
EXTERN  _MD5Final:NEAR
EXTERN  _MD5Init:NEAR
EXTERN  _MD5Update:NEAR

; data of this object, original 0xd2a000-0xd3aa82 (PE section _TEXT_HA)
_TEXT_HA SEGMENT DWORD PUBLIC USE32 'DATA'
_HaspMd5Context LABEL BYTE    ; 0xd2a000
        db      88 dup (0)
_HaspMd5Digest LABEL BYTE    ; 0xd2a058
        db      16 dup (0)
PUBLIC  _PADDING                ; md5.c: `extern unsigned char PADDING[64]`
_PADDING LABEL BYTE    ; 0xd2a068
        db      80h, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        db      48 dup (0)
_HaspBlock LABEL BYTE    ; 0xd2a0a8
        db      16 dup (0)
_HaspData_d2a0b8 LABEL BYTE    ; 0xd2a0b8
        db      0, 0
_HaspData_d2a0ba LABEL BYTE    ; 0xd2a0ba
        db      0
_HaspData_d2a0bb LABEL BYTE    ; 0xd2a0bb
        db      0
_HaspData_d2a0bc LABEL BYTE    ; 0xd2a0bc
        db      0, 0
_HaspData_d2a0be LABEL BYTE    ; 0xd2a0be
        db      0, 0
_HaspSavedEsp LABEL BYTE    ; 0xd2a0c0
        db      0, 0, 0, 0
_HaspStatus LABEL BYTE    ; 0xd2a0c4
        db      0, 0
_HaspData_d2a0c6 LABEL BYTE    ; 0xd2a0c6
        db      0, 0, 0, 0
_HaspData_d2a0ca LABEL BYTE    ; 0xd2a0ca
        db      'wtsapi32.dll'
        db      0
_HaspData_d2a0d7 LABEL BYTE    ; 0xd2a0d7
        db      'wfapi.dll'
        db      0
_HaspData_d2a0e1 LABEL BYTE    ; 0xd2a0e1
        db      'utildll.dll'
        db      0
_HaspWtsapi32 LABEL BYTE    ; 0xd2a0ed
        db      0, 0, 0, 0
_HaspWfapi LABEL BYTE    ; 0xd2a0f1
        db      0, 0, 0, 0
_HaspData_d2a0f5 LABEL BYTE    ; 0xd2a0f5
        db      0, 0, 0, 0
_HaspData_d2a0f9 LABEL BYTE    ; 0xd2a0f9
        db      'WTSQuerySessionInformationA'
        db      0
_HaspData_d2a115 LABEL BYTE    ; 0xd2a115
        db      'WFQuerySessionInformationA'
        db      0
_HaspData_d2a130 LABEL BYTE    ; 0xd2a130
        db      'WTSFreeMemory'
        db      0
_HaspData_d2a13e LABEL BYTE    ; 0xd2a13e
        db      'WFFreeMemory'
        db      0
_HaspApi_WFQuerySessionInformationA LABEL BYTE    ; 0xd2a14b
        db      0, 0, 0, 0
_HaspApi_WFFreeMemory LABEL BYTE    ; 0xd2a14f
        db      0, 0, 0, 0
_HaspTerminalApi LABEL BYTE    ; 0xd2a153
        db      0, 0, 0, 0
_HaspData_d2a157 LABEL BYTE    ; 0xd2a157
        db      0, 0, 0, 0
_HaspData_d2a15b LABEL BYTE    ; 0xd2a15b
        db      'System\CurrentControlSet\Control\ProductOptions'
        db      0
_HaspData_d2a18b LABEL BYTE    ; 0xd2a18b
        db      0, 0, 0, 0
_HaspData_d2a18f LABEL BYTE    ; 0xd2a18f
        db      0, 0, 0, 0
_HaspData_d2a193 LABEL BYTE    ; 0xd2a193
        db      0, 0, 0, 0
_HaspData_d2a197 LABEL BYTE    ; 0xd2a197
        db      0, 0, 0, 0
_HaspData_d2a19b LABEL BYTE    ; 0xd2a19b
        db      'ProductSuite'
        db      0
_HaspData_d2a1a8 LABEL BYTE    ; 0xd2a1a8
        db      'Terminal Server'
        db      0
_HaspData_d2a1b8 LABEL BYTE    ; 0xd2a1b8
        db      0, 0, 0, 0
_HaspData_d2a1bc LABEL BYTE    ; 0xd2a1bc
        db      0, 0, 0, 0
_HaspData_d2a1c0 LABEL BYTE    ; 0xd2a1c0
        db      0
        db      'ALADDIN'
        db      0
_HaspSemaphore LABEL BYTE    ; 0xd2a1c9
        db      0, 0, 0, 0
_HaspData_d2a1cd LABEL BYTE    ; 0xd2a1cd
        db      0, 0, 0, 0
_HaspData_d2a1d1 LABEL BYTE    ; 0xd2a1d1
        db      'GetModuleHandleA'
        db      0
_HaspApi_GetModuleHandleA LABEL BYTE    ; 0xd2a1e2
        db      0, 0, 0, 0
_HaspData_d2a1e6 LABEL BYTE    ; 0xd2a1e6
        db      'LoadLibraryA'
        db      0
_HaspApi_LoadLibraryA LABEL BYTE    ; 0xd2a1f3
        db      0, 0, 0, 0, 0, 0, 0, 0
_HaspOsVersionInfo LABEL BYTE    ; 0xd2a1fb
        db      148 dup (0)
_HaspData_d2a28f LABEL BYTE    ; 0xd2a28f
        db      156 dup (0)
_HaspNetapi32 LABEL BYTE    ; 0xd2a32b
        db      0, 0, 0, 0
_HaspData_d2a32f LABEL BYTE    ; 0xd2a32f
        dd      offset _HaspOs_GetLastError
_HaspData_d2a333 LABEL BYTE    ; 0xd2a333
        db      136 dup (0)
_HaspData_d2a3bb LABEL BYTE    ; 0xd2a3bb
        db      0, 0, 0, 0, 0, 0, 0, 0
_HaspApi_UTUnRegister LABEL BYTE    ; 0xd2a3c3
        db      0, 0, 0, 0
_HaspApi_UTRegister LABEL BYTE    ; 0xd2a3c7
        db      0, 0, 0, 0
_HaspData_d2a3cb LABEL BYTE    ; 0xd2a3cb
        db      'UTRegister'
        db      0
_HaspData_d2a3d6 LABEL BYTE    ; 0xd2a3d6
        db      'UTUnRegister'
        db      0
_HaspData_d2a3e3 LABEL BYTE    ; 0xd2a3e3
        db      'KERNEL32.DLL'
        db      0
_HaspData_d2a3f0 LABEL BYTE    ; 0xd2a3f0
        db      'USER32.DLL'
        db      0
_HaspData_d2a3fb LABEL BYTE    ; 0xd2a3fb
        db      'ADVAPI32.DLL'
        db      0
_HaspKernel32 LABEL BYTE    ; 0xd2a408
        db      0, 0, 0, 0
_HaspUser32 LABEL BYTE    ; 0xd2a40c
        db      0, 0, 0, 0
_HaspAdvapi32 LABEL BYTE    ; 0xd2a410
        db      0, 0, 0, 0, 0, 0, 0, 0
_HaspModule LABEL BYTE    ; 0xd2a418
        db      0, 0, 0, 0
_HaspData_d2a41c LABEL BYTE    ; 0xd2a41c
        db      'HASPUT16.DLL'
        db      0
_HaspData_d2a429 LABEL BYTE    ; 0xd2a429
        db      'NETAPI32.DLL'
        db      0
_HaspData_d2a436 LABEL BYTE    ; 0xd2a436
        db      'Netbios'
        db      0
_HaspApi_Netbios LABEL BYTE    ; 0xd2a43e
        db      0, 0, 0, 0
_HaspData_d2a442 LABEL BYTE    ; 0xd2a442
        db      'wsock32.dll'
        db      0
_HaspWsock32 LABEL BYTE    ; 0xd2a44e
        db      0, 0, 0, 0
_HaspData_d2a452 LABEL BYTE    ; 0xd2a452
        db      0, 0, 0, 0, 0, 0, 0, 0
_HaspData_d2a45a LABEL BYTE    ; 0xd2a45a
        db      'WSAStartup'
        db      0
_HaspApi_WSAStartup LABEL BYTE    ; 0xd2a465
        db      0, 0, 0, 0
_HaspData_d2a469 LABEL BYTE    ; 0xd2a469
        db      'socket'
        db      0
_HaspApi_socket LABEL BYTE    ; 0xd2a470
        db      0, 0, 0, 0
_HaspData_d2a474 LABEL BYTE    ; 0xd2a474
        db      'closesocket'
        db      0
_HaspApi_closesocket LABEL BYTE    ; 0xd2a480
        db      0, 0, 0, 0
_HaspData_d2a484 LABEL BYTE    ; 0xd2a484
        db      'connect'
        db      0
_HaspApi_connect LABEL BYTE    ; 0xd2a48c
        db      0, 0, 0, 0
_HaspData_d2a490 LABEL BYTE    ; 0xd2a490
        db      'send'
        db      0
_HaspApi_send LABEL BYTE    ; 0xd2a495
        db      0, 0, 0, 0
_HaspData_d2a499 LABEL BYTE    ; 0xd2a499
        db      'recv'
        db      0
_HaspApi_recv LABEL BYTE    ; 0xd2a49e
        db      0, 0, 0, 0
_HaspData_d2a4a2 LABEL BYTE    ; 0xd2a4a2
        db      'getsockname'
        db      0
_HaspApi_getsockname LABEL BYTE    ; 0xd2a4ae
        db      0, 0, 0, 0
_HaspData_d2a4b2 LABEL BYTE    ; 0xd2a4b2
        db      'bind'
        db      0
_HaspApi_bind LABEL BYTE    ; 0xd2a4b7
        db      0, 0, 0, 0
_HaspData_d2a4bb LABEL BYTE    ; 0xd2a4bb
        db      'listen'
        db      0
_HaspApi_listen LABEL BYTE    ; 0xd2a4c2
        db      0, 0, 0, 0
_HaspData_d2a4c6 LABEL BYTE    ; 0xd2a4c6
        db      'select'
        db      0
_HaspApi_select LABEL BYTE    ; 0xd2a4cd
        db      0, 0, 0, 0
_HaspData_d2a4d1 LABEL BYTE    ; 0xd2a4d1
        db      'recvfrom'
        db      0
_HaspApi_recvfrom LABEL BYTE    ; 0xd2a4da
        db      0, 0, 0, 0
_HaspData_d2a4de LABEL BYTE    ; 0xd2a4de
        db      'sendto'
        db      0
_HaspApi_sendto LABEL BYTE    ; 0xd2a4e5
        db      0, 0, 0, 0
_HaspData_d2a4e9 LABEL BYTE    ; 0xd2a4e9
        db      'WSAGetLastError'
        db      0
_HaspApi_WSAGetLastError LABEL BYTE    ; 0xd2a4f9
        db      0, 0, 0, 0
_HaspData_d2a4fd LABEL BYTE    ; 0xd2a4fd
        db      'WSAIsBlocking'
        db      0
_HaspApi_WSAIsBlocking LABEL BYTE    ; 0xd2a50b
        db      0, 0, 0, 0
_HaspData_d2a50f LABEL BYTE    ; 0xd2a50f
        db      'WSASetBlockingHook'
        db      0
_HaspApi_WSASetBlockingHook LABEL BYTE    ; 0xd2a522
        db      0, 0, 0, 0
_HaspData_d2a526 LABEL BYTE    ; 0xd2a526
        db      'GlobalAlloc'
        db      0
_HaspApi_GlobalAlloc LABEL BYTE    ; 0xd2a532
        db      0, 0, 0, 0
_HaspData_d2a536 LABEL BYTE    ; 0xd2a536
        db      'GlobalFree'
        db      0
_HaspApi_GlobalFree LABEL BYTE    ; 0xd2a541
        db      0, 0, 0, 0
_HaspData_d2a545 LABEL BYTE    ; 0xd2a545
        db      'GetCurrentProcessId'
        db      0
_HaspApi_GetCurrentProcessId LABEL BYTE    ; 0xd2a559
        db      0, 0, 0, 0
_HaspData_d2a55d LABEL BYTE    ; 0xd2a55d
        db      'GetEnvironmentStrings'
        db      0
_HaspApi_GetEnvironmentStrings LABEL BYTE    ; 0xd2a573
        db      0, 0, 0, 0
_HaspData_d2a577 LABEL BYTE    ; 0xd2a577
        db      'FreeEnvironmentStringsA'
        db      0
_HaspApi_FreeEnvironmentStringsA LABEL BYTE    ; 0xd2a58f
        db      0, 0, 0, 0
_HaspData_d2a593 LABEL BYTE    ; 0xd2a593
        db      'GetLastError'
        db      0
_HaspApi_GetLastError LABEL BYTE    ; 0xd2a5a0
        db      0, 0, 0, 0
_HaspData_d2a5a4 LABEL BYTE    ; 0xd2a5a4
        db      'ExitProcess'
        db      0
_HaspApi_ExitProcess LABEL BYTE    ; 0xd2a5b0
        db      0, 0, 0, 0
        db      'MessageBoxA'
        db      0, 0, 0, 0, 0
_HaspData_d2a5c4 LABEL BYTE    ; 0xd2a5c4
        db      0, 0
_HaspData_d2a5c6 LABEL BYTE    ; 0xd2a5c6
        db      'OpenFile'
        db      0
_HaspApi_OpenFile LABEL BYTE    ; 0xd2a5cf
        db      0, 0, 0, 0
_HaspData_d2a5d3 LABEL BYTE    ; 0xd2a5d3
        db      'ReadFile'
        db      0
_HaspApi_ReadFile LABEL BYTE    ; 0xd2a5dc
        db      0, 0, 0, 0
_HaspData_d2a5e0 LABEL BYTE    ; 0xd2a5e0
        db      'GetFileSize'
        db      0
_HaspApi_GetFileSize LABEL BYTE    ; 0xd2a5ec
        db      0, 0, 0, 0
_HaspData_d2a5f0 LABEL BYTE    ; 0xd2a5f0
        db      'CloseHandle'
        db      0
_HaspData_d2a5fc LABEL BYTE    ; 0xd2a5fc
        db      'GetTickCount'
        db      0
_HaspApi_GetTickCount LABEL BYTE    ; 0xd2a609
        db      0, 0, 0, 0
_HaspData_d2a60d LABEL BYTE    ; 0xd2a60d
        db      'GetVersionExA'
        db      0
_HaspApi_GetVersionExA LABEL BYTE    ; 0xd2a61b
        db      0, 0, 0, 0
_HaspData_d2a61f LABEL BYTE    ; 0xd2a61f
        db      'htons'
        db      0
_HaspApi_htons LABEL BYTE    ; 0xd2a625
        db      0, 0, 0, 0
_HaspData_d2a629 LABEL BYTE    ; 0xd2a629
        db      'FreeLibrary'
        db      0
_HaspApi_FreeLibrary LABEL BYTE    ; 0xd2a635
        db      0, 0, 0, 0
_HaspData_d2a639 LABEL BYTE    ; 0xd2a639
        db      'gethostname'
        db      0
_HaspApi_gethostname LABEL BYTE    ; 0xd2a645
        db      0, 0, 0, 0
_HaspData_d2a649 LABEL BYTE    ; 0xd2a649
        db      'gethostbyname'
        db      0
_HaspApi_gethostbyname LABEL BYTE    ; 0xd2a657
        db      0, 0, 0, 0
_HaspData_d2a65b LABEL BYTE    ; 0xd2a65b
        db      'gethostbyaddr'
        db      0
_HaspApi_gethostbyaddr LABEL BYTE    ; 0xd2a669
        db      0, 0, 0, 0
_HaspData_d2a66d LABEL BYTE    ; 0xd2a66d
        db      'WSACleanup'
        db      0
_HaspApi_WSACleanup LABEL BYTE    ; 0xd2a678
        db      0, 0, 0, 0
_HaspData_d2a67c LABEL BYTE    ; 0xd2a67c
        db      'setsockopt'
        db      0
_HaspApi_setsockopt LABEL BYTE    ; 0xd2a687
        db      0, 0, 0, 0
_HaspData_d2a68b LABEL BYTE    ; 0xd2a68b
        db      'ReleaseSemaphore'
        db      0
_HaspApi_ReleaseSemaphore LABEL BYTE    ; 0xd2a69c
        db      0, 0, 0, 0
_HaspData_d2a6a0 LABEL BYTE    ; 0xd2a6a0
        db      'OpenSemaphoreA'
        db      0
_HaspApi_OpenSemaphoreA LABEL BYTE    ; 0xd2a6af
        db      0, 0, 0, 0
_HaspData_d2a6b3 LABEL BYTE    ; 0xd2a6b3
        db      'CreateSemaphoreA'
        db      0
_HaspApi_CreateSemaphoreA LABEL BYTE    ; 0xd2a6c4
        db      0, 0, 0, 0
_HaspData_d2a6c8 LABEL BYTE    ; 0xd2a6c8
        db      'WaitForSingleObject'
        db      0
_HaspApi_WaitForSingleObject LABEL BYTE    ; 0xd2a6dc
        db      0, 0, 0, 0
_HaspData_d2a6e0 LABEL BYTE    ; 0xd2a6e0
        db      'CreateThread'
        db      0
_HaspApi_CreateThread LABEL BYTE    ; 0xd2a6ed
        db      0, 0, 0, 0
_HaspData_d2a6f1 LABEL BYTE    ; 0xd2a6f1
        db      'ExitThread'
        db      0
_HaspApi_ExitThread LABEL BYTE    ; 0xd2a6fc
        db      0, 0, 0, 0
_HaspData_d2a700 LABEL BYTE    ; 0xd2a700
        db      'GetExitCodeThread'
        db      0
_HaspApi_GetExitCodeThread LABEL BYTE    ; 0xd2a712
        db      0, 0, 0, 0
_HaspData_d2a716 LABEL BYTE    ; 0xd2a716
        db      'TerminateThread'
        db      0
_HaspApi_TerminateThread LABEL BYTE    ; 0xd2a726
        db      0, 0, 0, 0
_HaspData_d2a72a LABEL BYTE    ; 0xd2a72a
        db      'Sleep'
        db      0
_HaspApi_Sleep LABEL BYTE    ; 0xd2a730
        db      0, 0, 0, 0
_HaspData_d2a734 LABEL BYTE    ; 0xd2a734
        db      'VirtualLock'
        db      0
_HaspApi_VirtualLock LABEL BYTE    ; 0xd2a740
        db      0, 0, 0, 0
_HaspData_d2a744 LABEL BYTE    ; 0xd2a744
        db      'VirtualUnlock'
        db      0
_HaspApi_VirtualUnlock LABEL BYTE    ; 0xd2a752
        db      0, 0, 0, 0
_HaspData_d2a756 LABEL BYTE    ; 0xd2a756
        db      'IsBadReadPtr'
        db      0
_HaspApi_IsBadReadPtr LABEL BYTE    ; 0xd2a763
        db      0, 0, 0, 0
_HaspData_d2a767 LABEL BYTE    ; 0xd2a767
        db      'IsBadWritePtr'
        db      0
_HaspApi_IsBadWritePtr LABEL BYTE    ; 0xd2a775
        db      0, 0, 0, 0
_HaspData_d2a779 LABEL BYTE    ; 0xd2a779
        db      'GetCurrentProcessId'
        db      0
_HaspData_d2a78d LABEL BYTE    ; 0xd2a78d
        db      'OpenProcess'
        db      0
_HaspData_d2a799 LABEL BYTE    ; 0xd2a799
        db      'WriteProcessMemory'
        db      0
_HaspData_d2a7ac LABEL BYTE    ; 0xd2a7ac
        db      'GetProcessAffinityMask'
        db      0
_HaspData_d2a7c3 LABEL BYTE    ; 0xd2a7c3
        db      'SetThreadAffinityMask'
        db      0
_HaspData_d2a7d9 LABEL BYTE    ; 0xd2a7d9
        db      'GetCurrentThread'
        db      0
_HaspData_d2a7ea LABEL BYTE    ; 0xd2a7ea
        db      'GetCurrentProcess'
        db      0
_HaspData_d2a7fc LABEL BYTE    ; 0xd2a7fc
        db      'CreateFileA'
        db      0
_HaspData_d2a808 LABEL BYTE    ; 0xd2a808
        db      'DeviceIoControl'
        db      0
_HaspData_d2a818 LABEL BYTE    ; 0xd2a818
        db      'ProcessIdToSessionId'
        db      0
_HaspApi_ProcessIdToSessionId LABEL BYTE    ; 0xd2a82d
        db      0, 0, 0, 0
_HaspData_d2a831 LABEL BYTE    ; 0xd2a831
        db      'RegOpenKeyA'
        db      0
_HaspApi_RegOpenKeyA LABEL BYTE    ; 0xd2a83d
        db      0, 0, 0, 0
_HaspData_d2a841 LABEL BYTE    ; 0xd2a841
        db      'RegCloseKey'
        db      0
_HaspApi_RegCloseKey LABEL BYTE    ; 0xd2a84d
        db      0, 0, 0, 0
_HaspData_d2a851 LABEL BYTE    ; 0xd2a851
        db      'RegQueryValueExA'
        db      0
_HaspApi_RegQueryValueExA LABEL BYTE    ; 0xd2a862
        db      0, 0, 0, 0
_HaspData_d2a866 LABEL BYTE    ; 0xd2a866
        db      0, 0, 0, 0
_HaspData_d2a86a LABEL BYTE    ; 0xd2a86a
        db      0, 0, 0, 0
_HaspApi_CloseHandle LABEL BYTE    ; 0xd2a86e
        db      0, 0, 0, 0
_HaspApi_CreateFileA LABEL BYTE    ; 0xd2a872
        db      0, 0, 0, 0, 0, 0, 0, 0
_HaspApi_DeviceIoControl LABEL BYTE    ; 0xd2a87a
        db      0, 0, 0, 0
_HaspApi_GetCurrentProcess LABEL BYTE    ; 0xd2a87e
        db      0, 0, 0, 0
_HaspApi_GetCurrentThread LABEL BYTE    ; 0xd2a882
        db      0, 0, 0, 0
_HaspApi_SetThreadAffinityMask LABEL BYTE    ; 0xd2a886
        db      0, 0, 0, 0
_HaspApi_GetProcessAffinityMask LABEL BYTE    ; 0xd2a88a
        db      0, 0, 0, 0
_HaspApi_WriteProcessMemory LABEL BYTE    ; 0xd2a88e
        db      0, 0, 0, 0
_HaspApi_OpenProcess LABEL BYTE    ; 0xd2a892
        db      0, 0, 0, 0
_HaspApi_GetCurrentProcessId_d2a896 LABEL BYTE    ; 0xd2a896
        db      0, 0, 0, 0
_HaspData_d2a89a LABEL BYTE    ; 0xd2a89a
        db      0, 0, 0, 0
_HaspData_d2a89e LABEL BYTE    ; 0xd2a89e
        db      0, 0, 0, 0
_HaspData_d2a8a2 LABEL BYTE    ; 0xd2a8a2
        db      0, 0, 0, 0
_HaspData_d2a8a6 LABEL BYTE    ; 0xd2a8a6
        db      0, 0, 0, 0
_HaspData_d2a8aa LABEL BYTE    ; 0xd2a8aa
        db      0, 0, 0, 0
_HaspData_d2a8ae LABEL BYTE    ; 0xd2a8ae
        db      0, 0, 0, 0, 0, 0
_HaspData_d2a8b4 LABEL BYTE    ; 0xd2a8b4
        db      17 dup (0)
_HaspData_d2a8c5 LABEL BYTE    ; 0xd2a8c5
        db      17 dup (0)
_HaspData_d2a8d6 LABEL BYTE    ; 0xd2a8d6
        db      0, 0, 0, 0
_HaspData_d2a8da LABEL BYTE    ; 0xd2a8da
        db      0, 0, 0, 0
_HaspData_d2a8de LABEL BYTE    ; 0xd2a8de
        db      0, 0, 0, 0
_HaspData_d2a8e2 LABEL BYTE    ; 0xd2a8e2
        db      0FFh, 0FFh, 0FFh, 0FFh
_HaspData_d2a8e6 LABEL BYTE    ; 0xd2a8e6
        db      0, 0, 0, 0
_HaspData_d2a8ea LABEL BYTE    ; 0xd2a8ea
        db      0, 0, 0, 0
_HaspData_d2a8ee LABEL BYTE    ; 0xd2a8ee
        db      0, 0, 0, 0
_HaspData_d2a8f2 LABEL BYTE    ; 0xd2a8f2
        db      0, 0, 0, 0
_HaspData_d2a8f6 LABEL BYTE    ; 0xd2a8f6
        db      0, 0, 0, 0
_HaspData_d2a8fa LABEL BYTE    ; 0xd2a8fa
        db      0, 0, 0, 0
_HaspData_d2a8fe LABEL BYTE    ; 0xd2a8fe
        db      0, 0, 0, 0
_HaspData_d2a902 LABEL BYTE    ; 0xd2a902
        db      0, 0, 0, 0
_HaspData_d2a906 LABEL BYTE    ; 0xd2a906
        db      0, 0, 0, 0
_HaspData_d2a90a LABEL BYTE    ; 0xd2a90a
        db      0, 0, 0, 0
_HaspData_d2a90e LABEL BYTE    ; 0xd2a90e
        db      0, 0, 0, 0
_HaspData_d2a912 LABEL BYTE    ; 0xd2a912
        db      0, 0, 0, 0
_HaspData_d2a916 LABEL BYTE    ; 0xd2a916
        db      0, 0, 0, 0
_HaspData_d2a91a LABEL BYTE    ; 0xd2a91a
        db      0, 0, 0, 0
_HaspData_d2a91e LABEL BYTE    ; 0xd2a91e
        db      0, 0, 0, 0
_HaspData_d2a922 LABEL BYTE    ; 0xd2a922
        db      0, 0, 0, 0
_HaspData_d2a926 LABEL BYTE    ; 0xd2a926
        db      48h, 0, 0, 0
_HaspData_d2a92a LABEL BYTE    ; 0xd2a92a
        db      0, 0, 0, 0
_HaspData_d2a92e LABEL BYTE    ; 0xd2a92e
        db      0, 0, 0, 0
_HaspData_d2a932 LABEL BYTE    ; 0xd2a932
        db      0, 0, 0, 0
_HaspData_d2a936 LABEL BYTE    ; 0xd2a936
        db      0, 0, 0, 0
_HaspData_d2a93a LABEL BYTE    ; 0xd2a93a
        db      0, 0, 0, 0
_HaspData_d2a93e LABEL BYTE    ; 0xd2a93e
        db      0, 0, 0, 0
_HaspData_d2a942 LABEL BYTE    ; 0xd2a942
        db      0, 0, 0, 0
_HaspData_d2a946 LABEL BYTE    ; 0xd2a946
        db      0, 0, 0, 0
_HaspData_d2a94a LABEL BYTE    ; 0xd2a94a
        db      0, 0, 0, 0
_HaspData_d2a94e LABEL BYTE    ; 0xd2a94e
        db      0, 0, 0, 0
_HaspData_d2a952 LABEL BYTE    ; 0xd2a952
        db      0, 0, 0, 0
_HaspData_d2a956 LABEL BYTE    ; 0xd2a956
        db      0, 0, 0, 0
_HaspData_d2a95a LABEL BYTE    ; 0xd2a95a
        db      0, 0, 0, 0
_HaspData_d2a95e LABEL BYTE    ; 0xd2a95e
        db      0, 0, 0, 0
_HaspData_d2a962 LABEL BYTE    ; 0xd2a962
        db      0, 0, 0, 0
_HaspData_d2a966 LABEL BYTE    ; 0xd2a966
        db      0, 0, 0, 0
_HaspData_d2a96a LABEL BYTE    ; 0xd2a96a
        db      0, 0, 0, 0
_HaspData_d2a96e LABEL BYTE    ; 0xd2a96e
        db      0, 0, 0, 0
_HaspData_d2a972 LABEL BYTE    ; 0xd2a972
        db      0, 0, 0, 0
_HaspData_d2a976 LABEL BYTE    ; 0xd2a976
        db      0, 0, 0, 0
_HaspData_d2a97a LABEL BYTE    ; 0xd2a97a
        db      0, 0, 0, 0
_HaspData_d2a97e LABEL BYTE    ; 0xd2a97e
        db      0, 0, 0, 0
_HaspData_d2a982 LABEL BYTE    ; 0xd2a982
        db      0, 0, 0, 0
_HaspData_d2a986 LABEL BYTE    ; 0xd2a986
        db      0, 0, 0, 0
_HaspData_d2a98a LABEL BYTE    ; 0xd2a98a
        db      0, 0, 0, 0
_HaspData_d2a98e LABEL BYTE    ; 0xd2a98e
        db      0, 0, 0, 0
_HaspData_d2a992 LABEL BYTE    ; 0xd2a992
        db      0, 0, 0, 0
_HaspData_d2a996 LABEL BYTE    ; 0xd2a996
        db      0, 0, 0, 0
_HaspData_d2a99a LABEL BYTE    ; 0xd2a99a
        db      0, 0, 0, 0
_HaspData_d2a99e LABEL BYTE    ; 0xd2a99e
        db      0, 0, 0, 0
_HaspData_d2a9a2 LABEL BYTE    ; 0xd2a9a2
        db      0, 0, 0, 0
_HaspData_d2a9a6 LABEL BYTE    ; 0xd2a9a6
        db      0, 0, 0, 0
_HaspData_d2a9aa LABEL BYTE    ; 0xd2a9aa
        db      0, 0, 0, 0
_HaspPlatformId LABEL BYTE    ; 0xd2a9ae
        db      0FFh, 0FFh, 0FFh, 0FFh
_HaspDriverHandle LABEL BYTE    ; 0xd2a9b2
        db      0, 0, 0, 0
_HaspData_d2a9b6 LABEL BYTE    ; 0xd2a9b6
        db      0, 0, 0, 0, 0, 0, 0, 0, 0
_HaspData_d2a9bf LABEL BYTE    ; 0xd2a9bf
        db      0, 0, 0, 0
_HaspData_d2a9c3 LABEL BYTE    ; 0xd2a9c3
        db      0, 0, 0, 0
_HaspCoreEntry LABEL BYTE    ; 0xd2a9c7
        db      0, 0, 0, 0
_HaspData_d2a9cb LABEL BYTE    ; 0xd2a9cb
        db      0, 0, 0, 0
; The core, 0xd2a9cf-0xd3aa81 (65715 bytes): the part that talks to the dongle. Its bytes are in core.bin
; (most of it is encrypted in the exe; see GTA.md). MASM has no INCBIN: tools/match.py writes core.bin.inc
; (db lines) from core.bin before it assembles this file.
_HaspCore LABEL BYTE    ; 0xd2a9cf
        INCLUDE core.bin.inc
_TEXT_HA ENDS

_TEXT SEGMENT DWORD PUBLIC USE32 'CODE'
        ASSUME  cs:_TEXT, ds:NOTHING, es:NOTHING, ss:NOTHING

; Fills the pointer table of KERNEL32 / ADVAPI32 functions with GetProcAddress (names: the strings before each slot).
; 0x401fbb target: _HaspLoadKernelApis
_HaspLoadKernelApis PROC NEAR
        lea     esi, ds:[_HaspData_d2a1d1]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetModuleHandleA], eax
        lea     esi, ds:[_HaspData_d2a716]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_TerminateThread], eax
        lea     esi, ds:[_HaspData_d2a6e0]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_CreateThread], eax
        lea     esi, ds:[_HaspData_d2a6f1]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_ExitThread], eax
        lea     esi, ds:[_HaspData_d2a700]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetExitCodeThread], eax
        lea     esi, ds:[_HaspData_d2a72a]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_Sleep], eax
        lea     esi, ds:[_HaspData_d2a734]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_VirtualLock], eax
        lea     esi, ds:[_HaspData_d2a744]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_VirtualUnlock], eax
        lea     esi, ds:[_HaspData_d2a756]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_IsBadReadPtr], eax
        lea     esi, ds:[_HaspData_d2a767]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_IsBadWritePtr], eax
        lea     esi, ds:[_HaspData_d2a779]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetCurrentProcessId_d2a896], eax
        lea     esi, ds:[_HaspData_d2a78d]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_OpenProcess], eax
        lea     esi, ds:[_HaspData_d2a799]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_WriteProcessMemory], eax
        lea     esi, ds:[_HaspData_d2a7ea]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetCurrentProcess], eax
        lea     esi, ds:[_HaspData_d2a7d9]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetCurrentThread], eax
        lea     esi, ds:[_HaspData_d2a7ac]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetProcessAffinityMask], eax
        lea     esi, ds:[_HaspData_d2a7c3]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_SetThreadAffinityMask], eax
        lea     esi, ds:[_HaspData_d2a808]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_DeviceIoControl], eax
        lea     esi, ds:[_HaspData_d2a7fc]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_CreateFileA], eax
        lea     esi, ds:[_HaspData_d2a5d3]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_ReadFile], eax
        lea     esi, ds:[_HaspData_d2a5e0]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetFileSize], eax
        lea     esi, ds:[_HaspData_d2a5c6]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_OpenFile], eax
        lea     esi, ds:[_HaspData_d2a5f0]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_CloseHandle], eax
        lea     esi, ds:[_HaspData_d2a5a4]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_ExitProcess], eax
        lea     esi, ds:[_HaspData_d2a5fc]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetTickCount], eax
        lea     esi, ds:[_HaspData_d2a593]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetLastError], eax
        lea     esi, ds:[_HaspData_d2a60d]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetVersionExA], eax
        lea     esi, ds:[_HaspData_d2a6c8]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_WaitForSingleObject], eax
        lea     esi, ds:[_HaspData_d2a68b]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_ReleaseSemaphore], eax
        lea     esi, ds:[_HaspData_d2a6a0]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_OpenSemaphoreA], eax
        lea     esi, ds:[_HaspData_d2a6b3]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_CreateSemaphoreA], eax
        lea     esi, ds:[_HaspData_d2a577]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_FreeEnvironmentStringsA], eax
        lea     esi, ds:[_HaspData_d2a55d]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetEnvironmentStrings], eax
        lea     esi, ds:[_HaspData_d2a526]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GlobalAlloc], eax
        lea     esi, ds:[_HaspData_d2a536]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GlobalFree], eax
        lea     esi, ds:[_HaspData_d2a545]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_GetCurrentProcessId], eax
        lea     esi, ds:[_HaspData_d2a1e6]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_LoadLibraryA], eax
        lea     esi, ds:[_HaspData_d2a629]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_FreeLibrary], eax
        lea     esi, ds:[_HaspData_d2a831]
        push    esi
        mov     eax, dword ptr ds:[_HaspAdvapi32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_RegOpenKeyA], eax
        lea     esi, ds:[_HaspData_d2a841]
        push    esi
        mov     eax, dword ptr ds:[_HaspAdvapi32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_RegCloseKey], eax
        lea     esi, ds:[_HaspData_d2a851]
        push    esi
        mov     eax, dword ptr ds:[_HaspAdvapi32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_RegQueryValueExA], eax
        call    _HaspLoadTerminalApis
        ret
_HaspLoadKernelApis ENDP

; ProcessIdToSessionId; then wtsapi32.dll (WTSQuerySessionInformationA, WTSFreeMemory) or wfapi.dll (WF...).
; _HaspTerminalApi = 0 none, 1 wtsapi32, 2 wfapi. A DLL is loaded only if OpenFile finds it.
; 0x402370 target: _HaspLoadTerminalApis
_HaspLoadTerminalApis PROC NEAR
        lea     esi, ds:[_HaspData_d2a818]
        push    esi
        mov     eax, dword ptr ds:[_HaspKernel32]
        push    eax
        call    _GetProcAddress@8
        mov     dword ptr ds:[_HaspApi_ProcessIdToSessionId], eax
        mov     dword ptr ds:[_HaspData_d2a0f5], 1
        mov     eax, 4000h
        push    eax
        lea     eax, ds:[_HaspData_d2a333]
        push    eax
        lea     eax, ds:[_HaspData_d2a0e1]
        push    eax
        lea     esi, ds:[_HaspApi_OpenFile]
        call    dword ptr [esi]
        cmp     eax, -1
        jne     L_4023bc
        mov     dword ptr ds:[_HaspData_d2a0f5], 0
L_4023bc:
        cmp     dword ptr ds:[_HaspData_d2a0f5], 0
        je      L_402432
        mov     eax, 4000h
        push    eax
        lea     eax, ds:[_HaspData_d2a333]
        push    eax
        lea     eax, ds:[_HaspData_d2a0ca]
        push    eax
        lea     esi, ds:[_HaspApi_OpenFile]
        call    dword ptr [esi]
        cmp     eax, -1
        je      L_402432
        lea     eax, ds:[_HaspData_d2a0ca]
        push    eax
        call    dword ptr ds:[_HaspApi_LoadLibraryA]
        mov     dword ptr ds:[_HaspWtsapi32], eax
        cmp     eax, 0
        je      L_402432
        lea     edx, ds:[_HaspData_d2a0f9]
        push    edx
        push    eax
        call    _GetProcAddress@8
        cmp     eax, 0
        je      L_402432
        mov     dword ptr ds:[_HaspApi_WFQuerySessionInformationA], eax
        mov     eax, dword ptr ds:[_HaspWtsapi32]
        lea     edx, ds:[_HaspData_d2a130]
        push    edx
        push    eax
        call    _GetProcAddress@8
        cmp     eax, 0
        je      L_402432
        mov     dword ptr ds:[_HaspApi_WFFreeMemory], eax
        jmp     L_4024aa
L_402432:
        mov     eax, 4000h
        push    eax
        lea     eax, ds:[_HaspData_d2a333]
        push    eax
        lea     eax, ds:[_HaspData_d2a0d7]
        push    eax
        lea     esi, ds:[_HaspApi_OpenFile]
        call    dword ptr [esi]
        cmp     eax, -1
        je      L_40249f
        lea     eax, ds:[_HaspData_d2a0d7]
        push    eax
        call    dword ptr ds:[_HaspApi_LoadLibraryA]
        mov     dword ptr ds:[_HaspWfapi], eax
        cmp     eax, 0
        je      L_40249f
        lea     edx, ds:[_HaspData_d2a115]
        push    edx
        push    eax
        call    _GetProcAddress@8
        cmp     eax, 0
        je      L_40249f
        mov     dword ptr ds:[_HaspApi_WFQuerySessionInformationA], eax
        mov     eax, dword ptr ds:[_HaspWfapi]
        lea     edx, ds:[_HaspData_d2a13e]
        push    edx
        push    eax
        call    _GetProcAddress@8
        cmp     eax, 0
        je      L_40249f
        mov     dword ptr ds:[_HaspApi_WFFreeMemory], eax
        jmp     L_4024b5
L_40249f:
        mov     dword ptr ds:[_HaspTerminalApi], 0
        ret
L_4024aa:
        mov     dword ptr ds:[_HaspTerminalApi], 1
        ret
L_4024b5:
        mov     dword ptr ds:[_HaspTerminalApi], 2
        ret
_HaspLoadTerminalApis ENDP

; Stores the addresses of the OS wrappers below in the table that the core (_HaspCore) calls through,
; and _HaspCoreEntry = offset _HaspCore.
; 0x4024c0 target: _HaspInstallCallbacks
_HaspInstallCallbacks PROC NEAR
        mov     eax, offset _HaspOs_GetTickCount
        mov     dword ptr ds:[_HaspData_d2a9cb], eax
        mov     eax, offset _HaspAsm_402b5c
        mov     dword ptr ds:[_HaspData_d2a89a], eax
        mov     eax, offset _HaspOpenDriver
        mov     dword ptr ds:[_HaspData_d2a8a6], eax
        mov     eax, offset _HaspAsm_402c1f
        mov     dword ptr ds:[_HaspData_d2a9c3], eax
        mov     eax, offset _HaspOs_OpenFile
        mov     dword ptr ds:[_HaspData_d2a97e], eax
        mov     eax, offset _HaspOs_ReadFile
        mov     dword ptr ds:[_HaspData_d2a982], eax
        mov     eax, offset _HaspOs_GetFileSize
        mov     dword ptr ds:[_HaspData_d2a89e], eax
        mov     eax, offset _HaspOs_CloseHandle
        mov     dword ptr ds:[_HaspData_d2a986], eax
        mov     eax, offset _HaspOs_GetLastError
        mov     dword ptr ds:[_HaspData_d2a32f], eax
        mov     eax, offset _HaspLockPages
        mov     dword ptr ds:[_HaspData_d2a8de], eax
        mov     eax, offset _HaspGetSessionId
        mov     dword ptr ds:[_HaspData_d2a866], eax
        mov     eax, offset _HaspCheckPointer
        mov     dword ptr ds:[_HaspData_d2a86a], eax
        mov     eax, offset _HaspUnlockPages
        mov     dword ptr ds:[_HaspData_d2a8da], eax
        mov     eax, offset _HaspOpenNtDriver
        mov     dword ptr ds:[_HaspData_d2a8aa], eax
        mov     eax, offset _HaspCore
        mov     dword ptr ds:[_HaspCoreEntry], eax
        mov     eax, offset _HaspOs_UTUnRegister
        mov     dword ptr ds:[_HaspData_d2a922], eax
        mov     eax, offset _HaspMd5Final
        mov     dword ptr ds:[_HaspData_d2a8ea], eax
        mov     eax, offset _HaspMd5Update
        mov     dword ptr ds:[_HaspData_d2a8ee], eax
        mov     eax, offset _HaspMd5Init
        mov     dword ptr ds:[_HaspData_d2a8f2], eax
        mov     eax, offset _HaspOs_Sleep
        mov     dword ptr ds:[_HaspData_d2a8f6], eax
        mov     eax, offset _HaspOs_ExitThread
        mov     dword ptr ds:[_HaspData_d2a902], eax
        mov     eax, offset _HaspOs_GetExitCodeThread
        mov     dword ptr ds:[_HaspData_d2a8fe], eax
        mov     eax, offset _HaspOs_TerminateThread
        mov     dword ptr ds:[_HaspData_d2a8fa], eax
        mov     eax, offset _HaspOs_CreateThread
        mov     dword ptr ds:[_HaspData_d2a906], eax
        mov     eax, offset _HaspOs_CloseHandle_4033aa
        mov     dword ptr ds:[_HaspData_d2a90a], eax
        mov     eax, offset _HaspOs_WaitForSingleObject
        mov     dword ptr ds:[_HaspData_d2a90e], eax
        mov     eax, offset _HaspOpenSemaphore
        mov     dword ptr ds:[_HaspData_d2a916], eax
        mov     eax, offset _HaspOs_CreateSemaphoreA
        mov     dword ptr ds:[_HaspData_d2a91a], eax
        mov     eax, offset _HaspOs_ReleaseSemaphore
        mov     dword ptr ds:[_HaspData_d2a912], eax
        mov     eax, offset _HaspOs_Netbios
        mov     dword ptr ds:[_HaspData_d2a9a6], eax
        mov     eax, offset _HaspLoadNetbios
        mov     dword ptr ds:[_HaspData_d2a98a], eax
        mov     eax, offset _HaspFreeNetbios
        mov     dword ptr ds:[_HaspData_d2a8e6], eax
        mov     eax, offset _HaspOs_GetCurrentProcessId
        mov     dword ptr ds:[_HaspData_d2a992], eax
        mov     eax, offset _HaspOs_GlobalAlloc
        mov     dword ptr ds:[_HaspData_d2a99e], eax
        mov     eax, offset _HaspEmptyStdcall1@4
        mov     dword ptr ds:[_HaspData_d2a996], eax
        mov     eax, offset _HaspOs_GlobalFree
        mov     dword ptr ds:[_HaspData_d2a99a], eax
        mov     eax, offset _HaspOs_socket
        mov     dword ptr ds:[_HaspData_d2a976], eax
        mov     eax, offset _HaspOs_setsockopt
        mov     dword ptr ds:[_HaspData_d2a91e], eax
        mov     eax, offset _HaspOs_closesocket
        mov     dword ptr ds:[_HaspData_d2a97a], eax
        mov     eax, offset _HaspLoadWinsock
        mov     dword ptr ds:[_HaspData_d2a972], eax
        mov     eax, offset _HaspOs_WSAStartup
        mov     dword ptr ds:[_HaspData_d2a96e], eax
        mov     eax, offset _HaspOs_connect
        mov     dword ptr ds:[_HaspData_d2a96a], eax
        mov     eax, offset _HaspOs_send
        mov     dword ptr ds:[_HaspData_d2a966], eax
        mov     eax, offset _HaspOs_recv
        mov     dword ptr ds:[_HaspData_d2a962], eax
        mov     eax, offset _HaspOs_getsockname
        mov     dword ptr ds:[_HaspData_d2a95e], eax
        mov     eax, offset _HaspOs_bind
        mov     dword ptr ds:[_HaspData_d2a95a], eax
        mov     eax, offset _HaspOs_listen
        mov     dword ptr ds:[_HaspData_d2a956], eax
        mov     eax, offset _HaspOs_select
        mov     dword ptr ds:[_HaspData_d2a952], eax
        mov     eax, offset _HaspOs_recvfrom
        mov     dword ptr ds:[_HaspData_d2a94e], eax
        mov     eax, offset _HaspOs_sendto
        mov     dword ptr ds:[_HaspData_d2a94a], eax
        mov     eax, offset _HaspOs_WSAIsBlocking
        mov     dword ptr ds:[_HaspData_d2a946], eax
        mov     eax, offset _HaspAsm_402f10
        mov     dword ptr ds:[_HaspData_d2a942], eax
        mov     eax, offset _HaspOs_htons
        mov     dword ptr ds:[_HaspData_d2a93a], eax
        mov     eax, offset _HaspOs_FreeLibrary
        mov     dword ptr ds:[_HaspData_d2a936], eax
        mov     eax, offset _HaspOs_gethostname
        mov     dword ptr ds:[_HaspData_d2a932], eax
        mov     eax, offset _HaspOs_gethostbyname
        mov     dword ptr ds:[_HaspData_d2a92e], eax
        mov     eax, offset _HaspOs_gethostbyaddr
        mov     dword ptr ds:[_HaspData_d2a8d6], eax
        mov     eax, offset _HaspOs_WSACleanup
        mov     dword ptr ds:[_HaspData_d2a92a], eax
        ret
_HaspInstallCallbacks ENDP

; 0x402705 target: _HaspOs_Sleep
_HaspOs_Sleep PROC NEAR
        push    ecx
        push    edx
        push    esi
        push    edi
        push    ebp
        push    ebx
        call    dword ptr ds:[_HaspApi_Sleep]
        pop     ebp
        pop     edi
        pop     esi
        pop     edx
        pop     ecx
        ret
_HaspOs_Sleep ENDP

; VirtualLock, or a request to the driver device (CreateFileA / DeviceIoControl / CloseHandle) by platform.
; 0x402717 target: _HaspLockPages
_HaspLockPages PROC NEAR
        pushad
        cmp     dword ptr ds:[_HaspPlatformId], 1
        je      L_40272b
        push    ecx
        push    edx
        call    dword ptr ds:[_HaspApi_VirtualLock]
        jmp     L_402778
L_40272b:
        push    edx
        push    ecx
        lea     eax, ds:[_HaspData_d2a8c5]
        push    0
        push    80h
        push    3
        push    0
        push    0
        push    0C0000000h
        push    eax
        call    dword ptr ds:[_HaspApi_CreateFileA]
        pop     ecx
        pop     edx
        cmp     eax, -1
        je      L_402771
        push    eax
        push    0
        push    0
        push    ecx
        push    edx
        push    0
        push    0
        push    3
        push    eax
        call    dword ptr ds:[_HaspApi_DeviceIoControl]
        call    dword ptr ds:[_HaspApi_CloseHandle]
        sub     eax, eax
        jmp     L_402778
L_402771:
        popad
        mov     eax, 0FFFFFF9Ch
        ret
L_402778:
        popad
        ret
_HaspLockPages ENDP

; VirtualUnlock, the counterpart of _HaspLockPages.
; 0x40277a target: _HaspUnlockPages
_HaspUnlockPages PROC NEAR
        pushad
        cmp     dword ptr ds:[_HaspPlatformId], 1
        je      L_40278e
        push    ecx
        push    edx
        call    dword ptr ds:[_HaspApi_VirtualUnlock]
        jmp     L_4027cb
L_40278e:
        push    edx
        push    ecx
        lea     eax, ds:[_HaspData_d2a8c5]
        push    0
        push    80h
        push    3
        push    0
        push    0
        push    0C0000000h
        push    eax
        call    dword ptr ds:[_HaspApi_CreateFileA]
        pop     ecx
        pop     edx
        push    eax
        push    0
        push    0
        push    ecx
        push    edx
        push    0
        push    0
        push    4
        push    eax
        call    dword ptr ds:[_HaspApi_DeviceIoControl]
        call    dword ptr ds:[_HaspApi_CloseHandle]
L_4027cb:
        popad
        ret
_HaspUnlockPages ENDP

; IsBadReadPtr / IsBadWritePtr on a caller's buffer: edx = pointer, ecx = size, eax = access (3 from
; _HaspCheckCodecBuffer). Carry set = bad.
; 0x4027cd target: _HaspCheckPointer
_HaspCheckPointer PROC NEAR
        pushad
        push    eax
        push    ecx
        push    edx
        test    ax, 1
        je      L_4027ea
        push    ecx
        push    edx
        call    dword ptr ds:[_HaspApi_IsBadReadPtr]
        cmp     eax, 0
        je      L_4027ea
        pop     edx
        pop     ecx
        pop     eax
        stc
        jmp     L_402805
L_4027ea:
        pop     edx
        pop     ecx
        pop     eax
        test    ax, 2
        je      L_402804
        push    ecx
        push    edx
        call    dword ptr ds:[_HaspApi_IsBadWritePtr]
        cmp     ax, 0
        je      L_402804
        stc
        jmp     L_402805
L_402804:
        clc
L_402805:
        popad
        ret
_HaspCheckPointer ENDP

; eax = terminal session of this process: ProcessIdToSessionId, or WTS/WFQuerySessionInformationA (class 4).
; 0x402807 target: _HaspGetSessionId
_HaspGetSessionId PROC NEAR
        call    _HaspIsTerminalServer
        cmp     eax, 1
        je      L_402813
        jmp     L_402844
L_402813:
        cmp     dword ptr ds:[_HaspApi_ProcessIdToSessionId], 0
        jne     L_402824
        xor     eax, eax
        mov     ebx, 1
        ret
L_402824:
        call    dword ptr ds:[_HaspApi_GetCurrentProcessId_d2a896]
        lea     ebx, ds:[_HaspData_d2a0c6]
        push    ebx
        push    eax
        call    dword ptr ds:[_HaspApi_ProcessIdToSessionId]
        cmp     eax, 0
        je      L_40289f
        mov     eax, dword ptr ds:[_HaspData_d2a0c6]
        jmp     L_40289f
L_402844:
        cmp     dword ptr ds:[_HaspTerminalApi], 2
        je      L_402851
        xor     eax, eax
        jmp     L_40289f
L_402851:
        cmp     dword ptr ds:[_HaspApi_WFQuerySessionInformationA], 0
        jne     L_40285e
        xor     eax, eax
        jmp     L_40289f
L_40285e:
        lea     eax, ds:[_HaspData_d2a18b]
        push    eax
        lea     eax, ds:[_HaspData_d2a18f]
        push    eax
        mov     eax, 4
        push    eax
        mov     eax, 0FFFFFFFFh
        push    eax
        push    0
        call    dword ptr ds:[_HaspApi_WFQuerySessionInformationA]
        mov     eax, dword ptr ds:[_HaspData_d2a18f]
        mov     eax, dword ptr [eax]
        mov     dword ptr ds:[_HaspData_d2a0c6], eax
        mov     eax, dword ptr ds:[_HaspData_d2a18f]
        push    eax
        call    dword ptr ds:[_HaspApi_WFFreeMemory]
        mov     eax, dword ptr ds:[_HaspData_d2a0c6]
        jmp     L_40289f
L_40289f:
        xor     ebx, ebx
        ret
_HaspGetSessionId ENDP

; GetVersionExA, then HKLM System\CurrentControlSet\Control\ProductOptions, value ProductSuite:
; eax = 1 if the multi-string holds 'Terminal Server'.
; 0x4028a2 target: _HaspIsTerminalServer
_HaspIsTerminalServer PROC NEAR
        lea     eax, ds:[_HaspOsVersionInfo]
        mov     dword ptr [eax], 94h
        push    eax
        call    dword ptr ds:[_HaspApi_GetVersionExA]
        lea     eax, ds:[_HaspOsVersionInfo]
        cmp     dword ptr [eax+4], 5
        jae     L_4028c3
        jmp     L_4028ef
L_4028c3:
        lea     eax, ds:[_HaspData_d2a28f]
        mov     dword ptr [eax], 9Ch
        push    eax
        call    dword ptr ds:[_HaspApi_GetVersionExA]
        lea     eax, ds:[_HaspData_d2a28f]
        and     word ptr [eax+98h], 10h
        jne     L_402a30
        jmp     L_402a2a
L_4028ef:
        mov     dword ptr ds:[_HaspData_d2a157], 0
        lea     eax, ds:[_HaspData_d2a157]
        push    eax
        lea     eax, ds:[_HaspData_d2a15b]
        push    eax
        push    80000002h
        call    dword ptr ds:[_HaspApi_RegOpenKeyA]
        cmp     eax, 0
        je      L_402926
        mov     dword ptr ds:[_HaspData_d2a1bc], 0
        jmp     L_402a21
L_402926:
        lea     eax, ds:[_HaspData_d2a193]
        push    eax
        push    0
        lea     eax, ds:[_HaspData_d2a197]
        push    eax
        push    0
        lea     eax, ds:[_HaspData_d2a19b]
        push    eax
        push    dword ptr ds:[_HaspData_d2a157]
        call    dword ptr ds:[_HaspApi_RegQueryValueExA]
        cmp     eax, 0
        je      L_40295f
        mov     dword ptr ds:[_HaspData_d2a1bc], 0
        jmp     L_402a0c
L_40295f:
        push    dword ptr ds:[_HaspData_d2a193]
        push    40h
        call    dword ptr ds:[_HaspApi_GlobalAlloc]
        mov     dword ptr ds:[_HaspData_d2a1b8], eax
        cmp     eax, 0
        jne     L_402986
        mov     dword ptr ds:[_HaspData_d2a1bc], 0
        jmp     L_402a0c
L_402986:
        lea     eax, ds:[_HaspData_d2a193]
        push    eax
        push    dword ptr ds:[_HaspData_d2a1b8]
        lea     eax, ds:[_HaspData_d2a197]
        push    eax
        push    0
        lea     eax, ds:[_HaspData_d2a19b]
        push    eax
        push    dword ptr ds:[_HaspData_d2a157]
        call    dword ptr ds:[_HaspApi_RegQueryValueExA]
        cmp     eax, 0
        je      L_4029c0
        mov     dword ptr ds:[_HaspData_d2a1bc], 0
        jmp     L_402a00
L_4029c0:
        mov     esi, dword ptr ds:[_HaspData_d2a1b8]
L_4029c6:
        mov     edi, esi
        mov     ecx, 0
L_4029cd:
        cmp     byte ptr [edi], 0
        je      L_4029d6
        inc     ecx
        inc     edi
        jmp     L_4029cd
L_4029d6:
        lea     edi, ds:[_HaspData_d2a1a8]
        repe cmpsb
        je      L_4029ea
        add     esi, ecx
        inc     esi
        cmp     byte ptr [esi], 0
        je      L_4029f6
        jmp     L_4029c6
L_4029ea:
        mov     dword ptr ds:[_HaspData_d2a1bc], 1
        jmp     L_402a00
L_4029f6:
        mov     dword ptr ds:[_HaspData_d2a1bc], 0
L_402a00:
        push    dword ptr ds:[_HaspData_d2a1b8]
        call    dword ptr ds:[_HaspApi_GlobalFree]
L_402a0c:
        cmp     dword ptr ds:[_HaspData_d2a157], 0
        je      L_402a21
        mov     eax, dword ptr ds:[_HaspData_d2a157]
        push    eax
        call    dword ptr ds:[_HaspApi_RegCloseKey]
L_402a21:
        cmp     dword ptr ds:[_HaspData_d2a1bc], 0
        jne     L_402a30
L_402a2a:
        mov     eax, 0
        ret
L_402a30:
        mov     eax, 1
        ret
_HaspIsTerminalServer ENDP

; Opens the driver device (CreateFileA, name at _HaspData_d2a8b4) and asks its version with
; DeviceIoControl 9C402450h: wants signature FAFAh and version >= 400h. eax = 0 ok, -1 not there.
; 0x402a36 target: _HaspOpenNtDriver
_HaspOpenNtDriver PROC NEAR
        push    ebx
        push    ecx
        push    edx
        push    esi
        push    edi
        push    ebp
        test    byte ptr ds:[_HaspData_d2a1c0], 2
        jne     L_402aed
        push    0
        push    0
        push    3
        push    0
        push    3
        push    0C0000000h
        lea     eax, ds:[_HaspData_d2a8b4]
        push    eax
        call    dword ptr ds:[_HaspApi_CreateFileA]
        cmp     eax, -1
        je      L_402af4
        mov     esi, offset _HaspDriverHandle
        mov     dword ptr [esi], eax
        lea     eax, ds:[_HaspData_d2a8ae]
        mov     word ptr [eax], 0
        mov     dword ptr [eax+2], 0
        push    0
        lea     eax, ds:[_HaspData_d2a9bf]
        push    eax
        push    6
        lea     eax, ds:[_HaspData_d2a8ae]
        push    eax
        push    6
        lea     eax, ds:[_HaspData_d2a8ae]
        push    eax
        push    9C402450h
        lea     esi, ds:[_HaspDriverHandle]
        push    dword ptr [esi]
        call    dword ptr ds:[_HaspApi_DeviceIoControl]
        cmp     eax, 0
        je      L_402add
        lea     eax, ds:[_HaspData_d2a8ae]
        cmp     word ptr [eax+2], 0FAFAh
        jne     L_402add
        lea     eax, ds:[_HaspData_d2a8ae]
        cmp     word ptr [eax+4], 400h
        jb      L_402add
        mov     eax, 0
        jmp     L_402b02
L_402add:
        lea     esi, ds:[_HaspDriverHandle]
        push    dword ptr [esi]
        call    dword ptr ds:[_HaspApi_CloseHandle]
        jmp     L_402af4
L_402aed:
        mov     eax, 0FFFFFFFFh
        jmp     L_402b02
L_402af4:
        or      byte ptr ds:[_HaspData_d2a1c0], 2
        mov     eax, 0FFFFFFFFh
        jmp     L_402b02
L_402b02:
        pop     ebp
        pop     edi
        pop     esi
        pop     edx
        pop     ecx
        pop     ebx
        ret
_HaspOpenNtDriver ENDP

; 0x402b09 target: _HaspOs_CreateThread
_HaspOs_CreateThread PROC NEAR
        push    ecx
        push    edx
        push    esi
        push    edi
        push    ebp
        push    ebx
        push    0
        push    ebp
        push    eax
        push    0
        push    0
        call    dword ptr ds:[_HaspApi_CreateThread]
        pop     ebp
        pop     edi
        pop     esi
        pop     edx
        pop     ecx
        ret
_HaspOs_CreateThread ENDP

; 0x402b23 target: _HaspOs_TerminateThread
_HaspOs_TerminateThread PROC NEAR
        push    ecx
        push    edx
        push    esi
        push    edi
        push    ebp
        push    eax
        push    ebx
        call    dword ptr ds:[_HaspApi_TerminateThread]
        pop     ebp
        pop     edi
        pop     esi
        pop     edx
        pop     ecx
        ret
_HaspOs_TerminateThread ENDP

; 0x402b36 target: _HaspOs_ExitThread
_HaspOs_ExitThread PROC NEAR
        pushad
        push    eax
        call    dword ptr ds:[_HaspApi_ExitThread]
        popad
        ret
_HaspOs_ExitThread ENDP

; 0x402b40 target: _HaspOs_GetExitCodeThread
_HaspOs_GetExitCodeThread PROC NEAR
        pushad
        push    eax
        push    ebx
        call    dword ptr ds:[_HaspApi_GetExitCodeThread]
        popad
        ret
_HaspOs_GetExitCodeThread ENDP

; 0x402b4b target: _HaspOs_UTUnRegister
_HaspOs_UTUnRegister PROC NEAR
        lea     esi, ds:[_HaspModule]
        push    dword ptr [esi]
        lea     esi, ds:[_HaspApi_UTUnRegister]
        call    dword ptr [esi]
        ret
_HaspOs_UTUnRegister ENDP

; 0x402b5c target: _HaspAsm_402b5c
_HaspAsm_402b5c PROC NEAR
        cmp     dword ptr ds:[_HaspPlatformId], 0Ah
        je      L_402b67
        jmp     L_402b8a
L_402b67:
        push    0
        push    4
        mov     eax, dword ptr ds:[_HaspData_d2a9aa]
        push    eax
        call    dword ptr ds:[_HaspData_d2a93e]
        cmp     eax, 1
        jne     L_402b83
        mov     eax, 0
        jmp     L_402b8a
L_402b83:
        mov     eax, 0FFFFFF9Ch
        jmp     L_402b8a
L_402b8a:
        ret
_HaspAsm_402b5c ENDP

; CreateFileA on the device name for the platform (_HaspPlatformId: 1 = Windows 9x, 2 = NT). eax = 0 or -100.
; 0x402b8b target: _HaspOpenDriver
_HaspOpenDriver PROC NEAR
        cmp     dword ptr ds:[_HaspPlatformId], 2
        je      L_402bcf
        cmp     dword ptr ds:[_HaspPlatformId], 1
        je      L_402bb3
        cmp     dword ptr ds:[_HaspPlatformId], 0Ah
        je      L_402ba8
        jmp     L_402c13
L_402ba8:
        cmp     dword ptr ds:[_HaspData_d2a8e2], 0Ah
        je      L_402c13
        jmp     L_402c19
L_402bb3:
        call    _HaspOpenNtDriver
        cmp     eax, 0
        jne     L_402be1
        lea     eax, ds:[_HaspData_d2a8b4]
        mov     dword ptr ds:[_HaspData_d2a8a2], 9C402800h
        jmp     L_402bf1
L_402bcf:
        lea     eax, ds:[_HaspData_d2a9b6]
        mov     dword ptr ds:[_HaspData_d2a8a2], 9C402800h
        jmp     L_402bf1
L_402be1:
        lea     eax, ds:[_HaspData_d2a8c5]
        mov     dword ptr ds:[_HaspData_d2a8a2], 2
L_402bf1:
        push    0
        push    0
        push    3
        push    0
        push    3
        push    0C0000000h
        push    eax
        call    dword ptr ds:[_HaspApi_CreateFileA]
        cmp     eax, -1
        je      L_402c19
        mov     esi, offset _HaspDriverHandle
        mov     dword ptr [esi], eax
L_402c13:
        mov     eax, 0
        ret
L_402c19:
        mov     eax, 0FFFFFF9Ch
        ret
_HaspOpenDriver ENDP

; 0x402c1f target: _HaspAsm_402c1f
_HaspAsm_402c1f PROC NEAR
        cmp     dword ptr ds:[_HaspPlatformId], 2
        je      L_402d43
        cmp     dword ptr ds:[_HaspPlatformId], 1
        je      L_402d43
        push    esi
        lea     esi, ds:[_HaspData_d2a98e]
        cmp     dword ptr [esi], 28h
        jb      L_402c83
        cmp     dword ptr [esi], 31h
        ja      L_402c4c
        jmp     L_402c95
L_402c4c:
        cmp     dword ptr [esi], 58h
        je      L_402c95
        cmp     dword ptr [esi], 59h
        je      L_402c95
        cmp     dword ptr [esi], 34h
        je      L_402c95
        cmp     dword ptr [esi], 35h
        je      L_402c95
        cmp     dword ptr [esi], 60h
        je      L_402c95
        cmp     dword ptr [esi], 55h
        je      L_402c95
        cmp     dword ptr [esi], 64h
        je      L_402c95
        cmp     dword ptr [esi], 65h
        je      L_402c95
        cmp     dword ptr [esi], 78h
        je      L_402c95
        cmp     dword ptr [esi], 79h
        je      L_402c95
        cmp     dword ptr [esi], 7Dh
        je      L_402c95
L_402c83:
        lea     esi, ds:[_HaspData_d2a8e2]
        cmp     dword ptr [esi], 0Ah
        je      L_402c95
        mov     eax, 0FFFFFF9Ch
        pop     esi
        ret
L_402c95:
        pop     esi
        push    0
        push    3
        lea     eax, ds:[_HaspData_d2a926]
        push    eax
        call    dword ptr ds:[_HaspData_d2a93e]
        lea     esi, ds:[_HaspData_d2a9aa]
        mov     esi, dword ptr [esi]
        mov     eax, 0
        cmp     dword ptr ds:[_HaspData_d2a926], 48h
        jne     L_402cc2
        add     esi, 40h
        jmp     L_402cc8
L_402cc2:
        add     esi, dword ptr ds:[_HaspData_d2a926]
L_402cc8:
        cmp     dword ptr [esi], 0
        je      L_402cde
        lea     edi, ds:[_HaspData_d2a3bb]
        mov     dword ptr [edi], esi
        mov     dword ptr [edi+4], 0
        mov     eax, edi
L_402cde:
        push    eax
        lea     esi, ds:[_HaspData_d2a98e]
        cmp     dword ptr [esi], 28h
        jb      L_402d28
        cmp     dword ptr [esi], 31h
        ja      L_402cf1
        jmp     L_402d2c
L_402cf1:
        cmp     dword ptr [esi], 58h
        je      L_402d2c
        cmp     dword ptr [esi], 59h
        je      L_402d2c
        cmp     dword ptr [esi], 34h
        je      L_402d2c
        cmp     dword ptr [esi], 35h
        je      L_402d2c
        cmp     dword ptr [esi], 60h
        je      L_402d2c
        cmp     dword ptr [esi], 55h
        je      L_402d2c
        cmp     dword ptr [esi], 64h
        je      L_402d2c
        cmp     dword ptr [esi], 65h
        je      L_402d2c
        cmp     dword ptr [esi], 78h
        je      L_402d2c
        cmp     dword ptr [esi], 79h
        je      L_402d2c
        cmp     dword ptr [esi], 7Dh
        je      L_402d2c
L_402d28:
        push    0
        jmp     L_402d2e
L_402d2c:
        push    1
L_402d2e:
        lea     esi, ds:[_HaspData_d2a9aa]
        mov     eax, dword ptr [esi]
        push    eax
        call    dword ptr ds:[_HaspData_d2a93e]
        mov     eax, 0
        ret
L_402d43:
        push    0
        lea     eax, ds:[_HaspData_d2a9bf]
        push    eax
        push    dword ptr ds:[_HaspData_d2a926]
        lea     esi, ds:[_HaspData_d2a9aa]
        mov     eax, dword ptr [esi]
        push    eax
        push    dword ptr ds:[_HaspData_d2a926]
        lea     esi, ds:[_HaspData_d2a9aa]
        mov     eax, dword ptr [esi]
        push    eax
        push    dword ptr ds:[_HaspData_d2a8a2]
        lea     esi, ds:[_HaspDriverHandle]
        push    dword ptr [esi]
        call    dword ptr ds:[_HaspApi_DeviceIoControl]
        cmp     eax, 0
        je      L_402dac
        jmp     L_402d8a
        cmp     eax, 0
        je      L_402dac
L_402d8a:
        cmp     dword ptr ds:[_HaspData_d2a926], 8
        je      L_402da6
        lea     esi, ds:[_HaspDriverHandle]
        push    dword ptr [esi]
        call    dword ptr ds:[_HaspApi_CloseHandle]
        cmp     eax, 0
        je      L_402db2
L_402da6:
        mov     eax, 0
        ret
L_402dac:
        mov     eax, 0FFFFFF9Bh
        ret
L_402db2:
        mov     eax, 0FFFFFF9Ah
        ret
_HaspAsm_402c1f ENDP

; 0x402db8 target: _HaspOs_GetTickCount
_HaspOs_GetTickCount PROC NEAR
        push    ecx
        push    edx
        push    esi
        call    dword ptr ds:[_HaspApi_GetTickCount]
        pop     esi
        pop     edx
        pop     ecx
        ret
_HaspOs_GetTickCount ENDP

; 0x402dc5 target: _HaspOs_GetLastError
_HaspOs_GetLastError PROC NEAR
        push    esi
        call    dword ptr ds:[_HaspApi_GetLastError]
        pop     esi
        ret
_HaspOs_GetLastError ENDP

; 0x402dce target: _HaspOs_OpenFile
_HaspOs_OpenFile PROC NEAR
        push    esi
        push    edi
        push    eax
        lea     eax, ds:[_HaspData_d2a333]
        push    eax
        push    edx
        call    dword ptr ds:[_HaspApi_OpenFile]
        cmp     eax, -1
        je      L_402de7
        clc
        jmp     L_402def
L_402de7:
        call    _HaspOs_GetLastError
        stc
        jmp     L_402def
L_402def:
        pop     edi
        pop     esi
        ret
_HaspOs_OpenFile ENDP

; 0x402df2 target: _HaspOs_ReadFile
_HaspOs_ReadFile PROC NEAR
        push    esi
        push    edi
        push    0
        lea     eax, ds:[_HaspData_d2a452]
        push    eax
        push    ecx
        push    edx
        and     ebx, 0FFFFh
        push    ebx
        call    dword ptr ds:[_HaspApi_ReadFile]
        cmp     eax, 0
        je      L_402e1c
        lea     esi, ds:[_HaspData_d2a452]
        mov     eax, dword ptr [esi]
        clc
        jmp     L_402e24
L_402e1c:
        call    _HaspOs_GetLastError
        stc
        jmp     L_402e24
L_402e24:
        pop     edi
        pop     esi
        ret
_HaspOs_ReadFile ENDP

; 0x402e27 target: _HaspOs_GetFileSize
_HaspOs_GetFileSize PROC NEAR
        push    esi
        push    edi
        push    0
        push    eax
        call    dword ptr ds:[_HaspApi_GetFileSize]
        cmp     eax, 0
        je      L_402e3a
        clc
        jmp     L_402e42
L_402e3a:
        call    _HaspOs_GetLastError
        stc
        jmp     L_402e42
L_402e42:
        pop     edi
        pop     esi
        ret
_HaspOs_GetFileSize ENDP

; 0x402e45 target: _HaspOs_CloseHandle
_HaspOs_CloseHandle PROC NEAR
        push    esi
        push    edi
        and     ebx, 0FFFFh
        push    ebx
        call    dword ptr ds:[_HaspApi_CloseHandle]
        cmp     eax, 0
        je      L_402e5c
        clc
        jmp     L_402e64
L_402e5c:
        call    _HaspOs_GetLastError
        stc
        jmp     L_402e64
L_402e64:
        pop     edi
        pop     esi
        ret
_HaspOs_CloseHandle ENDP

; 0x402e67 target: _HaspOs_GlobalAlloc
_HaspOs_GlobalAlloc PROC NEAR
        push    esi
        push    ebx
        push    ecx
        push    edx
        push    eax
        mov     eax, 40h
        push    eax
        call    dword ptr ds:[_HaspApi_GlobalAlloc]
        pop     edx
        pop     ecx
        pop     ebx
        pop     esi
        ret
_HaspOs_GlobalAlloc ENDP

; 0x402e7d target: _HaspOs_GlobalFree
_HaspOs_GlobalFree PROC NEAR
        push    edi
        push    esi
        push    ebx
        push    ecx
        push    edx
        push    eax
        call    dword ptr ds:[_HaspApi_GlobalFree]
        pop     edx
        pop     ecx
        pop     ebx
        pop     esi
        pop     edi
        ret
_HaspOs_GlobalFree ENDP

; 0x402e8f target: _HaspOs_Netbios
_HaspOs_Netbios PROC NEAR
        push    esi
        push    ebx
        call    dword ptr ds:[_HaspApi_Netbios]
        pop     esi
        ret
_HaspOs_Netbios ENDP

; LoadLibraryA('NETAPI32.DLL'), GetProcAddress('Netbios').
; 0x402e99 target: _HaspLoadNetbios
_HaspLoadNetbios PROC NEAR
        push    esi
        lea     eax, ds:[_HaspApi_Netbios]
        cmp     dword ptr [eax], 0
        je      L_402ea7
        jmp     L_402edb
L_402ea7:
        lea     eax, ds:[_HaspData_d2a429]
        push    eax
        call    _LoadLibraryA@4
        cmp     eax, 0
        jne     L_402eba
        jmp     L_402ee2
L_402eba:
        mov     dword ptr ds:[_HaspNetapi32], eax
        lea     ebx, ds:[_HaspData_d2a436]
        push    ebx
        push    eax
        call    _GetProcAddress@8
        cmp     eax, 0
        jne     L_402ed3
        jmp     L_402ee2
L_402ed3:
        lea     esi, ds:[_HaspApi_Netbios]
        mov     dword ptr [esi], eax
L_402edb:
        mov     eax, 0
        jmp     L_402ee9
L_402ee2:
        mov     eax, 0FFFFFFFFh
        jmp     L_402ee9
L_402ee9:
        pop     esi
        ret
_HaspLoadNetbios ENDP

; FreeLibrary of the NETAPI32 handle.
; 0x402eeb target: _HaspFreeNetbios
_HaspFreeNetbios PROC NEAR
        mov     eax, dword ptr ds:[_HaspNetapi32]
        call    _HaspOs_FreeLibrary
        ret
_HaspFreeNetbios ENDP

; 0x402ef6 target: _HaspOs_GetCurrentProcessId
_HaspOs_GetCurrentProcessId PROC NEAR
        push    esi
        call    dword ptr ds:[_HaspApi_GetCurrentProcessId]
        pop     esi
        ret
_HaspOs_GetCurrentProcessId ENDP

; 0x402eff target: _HaspOs_WSAIsBlocking
_HaspOs_WSAIsBlocking PROC NEAR
        call    dword ptr ds:[_HaspApi_WSAIsBlocking]
        cmp     eax, -1
        jne     L_402f0f
        call    _HaspOs_WSAGetLastError
L_402f0f:
        ret
_HaspOs_WSAIsBlocking ENDP

; 0x402f10 target: _HaspAsm_402f10
_HaspAsm_402f10 PROC NEAR
        push    esi
        call    dword ptr ds:[_HaspApi_WSASetBlockingHook]
        call    dword ptr [esi]
        cmp     eax, -1
        jne     L_402f23
        call    _HaspOs_WSAGetLastError
L_402f23:
        ret
_HaspAsm_402f10 ENDP

; 0x402f24 target: _HaspOs_sendto
_HaspOs_sendto PROC NEAR
        push    ecx
        push    edi
        push    0
        push    ebx
        push    esi
        push    eax
        call    dword ptr ds:[_HaspApi_sendto]
        cmp     eax, -1
        jne     L_402f3b
        call    _HaspOs_WSAGetLastError
L_402f3b:
        ret
_HaspOs_sendto ENDP

; 0x402f3c target: _HaspOs_recvfrom
_HaspOs_recvfrom PROC NEAR
        push    ecx
        push    edi
        push    0
        push    ebx
        push    esi
        push    eax
        call    dword ptr ds:[_HaspApi_recvfrom]
        cmp     eax, -1
        jne     L_402f53
        call    _HaspOs_WSAGetLastError
L_402f53:
        ret
_HaspOs_recvfrom ENDP

; 0x402f54 target: _HaspOs_select
_HaspOs_select PROC NEAR
        push    esi
        push    edx
        push    ecx
        push    ebx
        push    eax
        call    dword ptr ds:[_HaspApi_select]
        cmp     eax, -1
        jne     L_402f69
        call    _HaspOs_WSAGetLastError
L_402f69:
        ret
_HaspOs_select ENDP

; 0x402f6a target: _HaspOs_listen
_HaspOs_listen PROC NEAR
        push    ebx
        push    eax
        call    dword ptr ds:[_HaspApi_listen]
        cmp     eax, -1
        jne     L_402f7c
        call    _HaspOs_WSAGetLastError
L_402f7c:
        ret
_HaspOs_listen ENDP

; 0x402f7d target: _HaspOs_bind
_HaspOs_bind PROC NEAR
        push    ebx
        push    esi
        push    eax
        call    dword ptr ds:[_HaspApi_bind]
        cmp     eax, -1
        jne     L_402f90
        call    _HaspOs_WSAGetLastError
L_402f90:
        ret
_HaspOs_bind ENDP

; 0x402f91 target: _HaspOs_getsockname
_HaspOs_getsockname PROC NEAR
        push    edi
        push    esi
        push    eax
        call    dword ptr ds:[_HaspApi_getsockname]
        cmp     eax, -1
        jne     L_402fa4
        call    _HaspOs_WSAGetLastError
L_402fa4:
        ret
_HaspOs_getsockname ENDP

; 0x402fa5 target: _HaspOs_recv
_HaspOs_recv PROC NEAR
        push    eax
        push    ebx
        push    ecx
        push    edx
        call    dword ptr ds:[_HaspApi_recv]
        cmp     eax, -1
        jne     L_402fb9
        call    _HaspOs_WSAGetLastError
L_402fb9:
        ret
_HaspOs_recv ENDP

; 0x402fba target: _HaspOs_send
_HaspOs_send PROC NEAR
        push    eax
        push    ebx
        push    esi
        push    edx
        call    dword ptr ds:[_HaspApi_send]
        cmp     eax, -1
        jne     L_402fce
        call    _HaspOs_WSAGetLastError
L_402fce:
        ret
_HaspOs_send ENDP

; 0x402fcf target: _HaspOs_connect
_HaspOs_connect PROC NEAR
        push    eax
        push    ebx
        push    ecx
        call    dword ptr ds:[_HaspApi_connect]
        cmp     eax, -1
        jne     L_402fe2
        call    _HaspOs_WSAGetLastError
L_402fe2:
        ret
_HaspOs_connect ENDP

; 0x402fe3 target: _HaspOs_WSAStartup
_HaspOs_WSAStartup PROC NEAR
        push    eax
        push    ebx
        call    dword ptr ds:[_HaspApi_WSAStartup]
        ret
_HaspOs_WSAStartup ENDP

; LoadLibraryA('wsock32.dll') and GetProcAddress of the socket functions (names: the strings before each slot).
; 0x402fec target: _HaspLoadWinsock
_HaspLoadWinsock PROC NEAR
        lea     edx, ds:[_HaspData_d2a442]
        push    edx
        call    _LoadLibraryA@4
        cmp     eax, 0
        je      L_40326c
        push    eax
        lea     esi, ds:[_HaspWsock32]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a45a]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_WSAStartup]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4e9]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_WSAGetLastError]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a469]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_socket]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a67c]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_setsockopt]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a474]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_closesocket]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a484]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_connect]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a490]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_send]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a499]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_recv]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4a2]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_getsockname]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4b2]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_bind]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4bb]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_listen]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4c6]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_select]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4d1]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_recvfrom]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4de]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_sendto]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a4fd]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_WSAIsBlocking]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a50f]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_WSASetBlockingHook]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a61f]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_htons]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a639]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_gethostname]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a649]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_gethostbyname]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a65b]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_gethostbyaddr]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspData_d2a66d]
        push    esi
        lea     esi, ds:[_HaspWsock32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_WSACleanup]
        mov     dword ptr [esi], eax
        pop     eax
L_40326c:
        ret
_HaspLoadWinsock ENDP

; 0x40326d target: _HaspOs_socket
_HaspOs_socket PROC NEAR
        push    eax
        push    ebx
        push    ecx
        call    dword ptr ds:[_HaspApi_socket]
        cmp     eax, -1
        jne     L_403280
        call    _HaspOs_WSAGetLastError
L_403280:
        ret
_HaspOs_socket ENDP

; 0x403281 target: _HaspOs_setsockopt
_HaspOs_setsockopt PROC NEAR
        push    eax
        push    ebx
        push    ecx
        push    edx
        push    edi
        call    dword ptr ds:[_HaspApi_setsockopt]
        cmp     eax, -1
        jne     L_403296
        call    _HaspOs_WSAGetLastError
L_403296:
        ret
_HaspOs_setsockopt ENDP

; 0x403297 target: _HaspOs_closesocket
_HaspOs_closesocket PROC NEAR
        xor     eax, eax
        mov     ax, dx
        push    eax
        call    dword ptr ds:[_HaspApi_closesocket]
        ret
_HaspOs_closesocket ENDP

; 0x4032a4: _HaspEmptyStdcall1@4, compiler output, is in empty.c. The 15 bytes below keep its place: the
; routines of this file call each other with relative calls that the assembler resolves, so the distances
; across the gap must stay (in the original, the C listing was part of the same assembly).
_HaspGap_4032a4 PROC NEAR       ; a PROC so that the routine before it ends here for ./match
        db      15 dup (0CCh)
_HaspGap_4032a4 ENDP

; 0x4032b3 target: _HaspOs_htons
_HaspOs_htons PROC NEAR
        push    eax
        call    dword ptr ds:[_HaspApi_htons]
        cmp     eax, -1
        jne     L_4032c4
        call    _HaspOs_WSAGetLastError
L_4032c4:
        ret
_HaspOs_htons ENDP

; 0x4032c5 target: _HaspOs_FreeLibrary
_HaspOs_FreeLibrary PROC NEAR
        push    eax
        call    dword ptr ds:[_HaspApi_FreeLibrary]
        cmp     eax, -1
        jne     L_4032d6
        call    _HaspOs_WSAGetLastError
L_4032d6:
        ret
_HaspOs_FreeLibrary ENDP

; 0x4032d7 target: _HaspOs_gethostname
_HaspOs_gethostname PROC NEAR
        push    ebx
        push    eax
        call    dword ptr ds:[_HaspApi_gethostname]
        cmp     eax, -1
        jne     L_4032e9
        call    _HaspOs_WSAGetLastError
L_4032e9:
        ret
_HaspOs_gethostname ENDP

; 0x4032ea target: _HaspOs_gethostbyname
_HaspOs_gethostbyname PROC NEAR
        push    eax
        call    dword ptr ds:[_HaspApi_gethostbyname]
        cmp     eax, -1
        jne     L_4032fb
        call    _HaspOs_WSAGetLastError
L_4032fb:
        ret
_HaspOs_gethostbyname ENDP

; 0x4032fc target: _HaspOs_gethostbyaddr
_HaspOs_gethostbyaddr PROC NEAR
        push    ebx
        push    ecx
        push    eax
        call    dword ptr ds:[_HaspApi_gethostbyaddr]
        cmp     eax, -1
        jne     L_40330f
        call    _HaspOs_WSAGetLastError
L_40330f:
        ret
_HaspOs_gethostbyaddr ENDP

; 0x403310 target: _HaspOs_WSACleanup
_HaspOs_WSACleanup PROC NEAR
        call    dword ptr ds:[_HaspApi_WSACleanup]
        ret
_HaspOs_WSACleanup ENDP

; OpenSemaphoreA(SEMAPHORE_ALL_ACCESS, TRUE, name), CreateSemaphoreA if there is none; handle in _HaspSemaphore.
; 0x403317 target: _HaspOpenSemaphore
_HaspOpenSemaphore PROC NEAR
        push    ecx
        push    edx
        cmp     eax, 0
        jne     L_403350
        push    ebx
        push    ebx
        mov     eax, 1
        push    eax
        mov     eax, 1F0003h
        push    eax
        call    dword ptr ds:[_HaspApi_OpenSemaphoreA]
        pop     ebx
        cmp     eax, 0
        jne     L_403344
        call    _HaspOs_CreateSemaphoreA
        mov     dword ptr ds:[_HaspSemaphore], eax
        jmp     L_403357
L_403344:
        mov     dword ptr ds:[_HaspSemaphore], eax
        call    _HaspOs_ReleaseSemaphore
        jmp     L_403350
L_403350:
        mov     dword ptr ds:[_HaspSemaphore], eax
        jmp     L_403357
L_403357:
        mov     eax, dword ptr ds:[_HaspSemaphore]
        pop     edx
        pop     ecx
        ret
_HaspOpenSemaphore ENDP

; 0x40335f target: _HaspOs_CreateSemaphoreA
_HaspOs_CreateSemaphoreA PROC NEAR
        push    ebx
        mov     eax, 0Ah
        push    eax
        mov     eax, 0
        push    eax
        mov     eax, 0
        push    eax
        call    dword ptr ds:[_HaspApi_CreateSemaphoreA]
        ret
_HaspOs_CreateSemaphoreA ENDP

; 0x403379 target: _HaspOs_ReleaseSemaphore
_HaspOs_ReleaseSemaphore PROC NEAR
        push    eax
        push    ecx
        push    edx
        mov     ebx, eax
        lea     eax, ds:[_HaspData_d2a1cd]
        push    eax
        mov     eax, 1
        push    eax
        push    ebx
        call    dword ptr ds:[_HaspApi_ReleaseSemaphore]
        pop     edx
        pop     ecx
        pop     eax
        ret
_HaspOs_ReleaseSemaphore ENDP

; 0x403396 target: _HaspOs_WaitForSingleObject
_HaspOs_WaitForSingleObject PROC NEAR
        push    ecx
        push    edx
        mov     ebx, eax
        mov     eax, 0Ah
        push    eax
        push    ebx
        call    dword ptr ds:[_HaspApi_WaitForSingleObject]
        pop     edx
        pop     ecx
        ret
_HaspOs_WaitForSingleObject ENDP

; 0x4033aa target: _HaspOs_CloseHandle_4033aa
_HaspOs_CloseHandle_4033aa PROC NEAR
        push    eax
        call    dword ptr ds:[_HaspApi_CloseHandle]
        ret
_HaspOs_CloseHandle_4033aa ENDP

; 0x4033b2 target: _HaspOs_WSAGetLastError
_HaspOs_WSAGetLastError PROC NEAR
        push    eax
        call    dword ptr ds:[_HaspApi_WSAGetLastError]
        mov     ebx, eax
        pop     eax
        ret
_HaspOs_WSAGetLastError ENDP

; MD5Init(&_HaspMd5Context)
; 0x4033bd target: _HaspMd5Init
_HaspMd5Init PROC NEAR
        lea     eax, ds:[_HaspMd5Context]
        push    eax
        call    _MD5Init
        add     esp, 4
        ret
_HaspMd5Init ENDP

; MD5Update(&_HaspMd5Context, buffer, length)
; 0x4033cd target: _HaspMd5Update
_HaspMd5Update PROC NEAR
        push    ecx
        push    esi
        lea     eax, ds:[_HaspMd5Context]
        push    eax
        call    _MD5Update
        add     esp, 0Ch
        ret
_HaspMd5Update ENDP

; MD5Final(&_HaspMd5Context); esi = &_HaspMd5Context.digest
; 0x4033df target: _HaspMd5Final
_HaspMd5Final PROC NEAR
        lea     eax, ds:[_HaspMd5Context]
        push    eax
        call    _MD5Final
        add     esp, 4
        lea     esi, ds:[_HaspMd5Digest]
        ret
_HaspMd5Final ENDP

; Register interface of the API: bh = service, bl = port, eax = seed, ecx / edx = passwords, esi / edi = parameters.
; First call: module handles of KERNEL32 / USER32 / ADVAPI32, the API tables, GetVersionExA -> _HaspPlatformId,
; on Win32s (platform 0) UTRegister with HASPUT16.DLL; then _HaspInstallCallbacks. Every call: the two
; data-coding services are done here (_HaspCodecService), every other one goes to the core through _HaspCoreEntry.
; 0x4033f5 target: _HaspCall
_HaspCall PROC NEAR
        pushad
        lea     esi, ds:[_HaspPlatformId]
        cmp     dword ptr [esi], -1
        je      L_403413
        pushad
        lea     esi, ds:[_HaspApi_GetEnvironmentStrings]
        call    dword ptr [esi]
        lea     esi, ds:[_HaspData_d2a9a2]
        mov     dword ptr [esi], eax
        popad
L_403413:
        lea     esi, ds:[_HaspPlatformId]
        cmp     dword ptr [esi], -1
        jne     L_4035de
        lea     eax, ds:[_HaspData_d2a3e3]
        push    eax
        call    _GetModuleHandleA@4
        lea     esi, ds:[_HaspKernel32]
        mov     dword ptr [esi], eax
        lea     eax, ds:[_HaspData_d2a3f0]
        push    eax
        call    _GetModuleHandleA@4
        cmp     eax, 0
        jne     L_403453
        lea     eax, ds:[_HaspData_d2a3f0]
        push    eax
        call    _LoadLibraryA@4
L_403453:
        lea     esi, ds:[_HaspUser32]
        mov     dword ptr [esi], eax
        lea     eax, ds:[_HaspData_d2a3fb]
        push    eax
        call    _GetModuleHandleA@4
        cmp     eax, 0
        jne     L_403478
        lea     eax, ds:[_HaspData_d2a3fb]
        push    eax
        call    _LoadLibraryA@4
L_403478:
        lea     esi, ds:[_HaspAdvapi32]
        mov     dword ptr [esi], eax
        call    _HaspLoadKernelApis
        lea     esi, ds:[_HaspApi_GetEnvironmentStrings]
        call    dword ptr [esi]
        lea     esi, ds:[_HaspData_d2a9a2]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspOsVersionInfo]
        mov     dword ptr [esi], 94h
        push    esi
        lea     esi, ds:[_HaspApi_GetVersionExA]
        call    dword ptr [esi]
        lea     esi, ds:[_HaspOsVersionInfo]
        mov     eax, dword ptr [esi+10h]
        lea     esi, ds:[_HaspPlatformId]
        mov     dword ptr [esi], eax
        cmp     eax, 2
        je      L_4035d9
        cmp     eax, 1
        je      L_4035d9
        lea     eax, ds:[_HaspData_d2a3cb]
        push    eax
        lea     esi, ds:[_HaspKernel32]
        mov     eax, dword ptr [esi]
        push    eax
        call    _GetProcAddress@8
        cmp     eax, 0
        jne     L_4034f8
        lea     esi, ds:[_HaspPlatformId]
        mov     dword ptr [esi], 0Ch
        jmp     L_4035bc
L_4034f8:
        lea     esi, ds:[_HaspApi_UTRegister]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspKernel32]
        mov     eax, dword ptr [esi]
        lea     esi, ds:[_HaspData_d2a3d6]
        push    esi
        push    eax
        call    _GetProcAddress@8
        lea     esi, ds:[_HaspApi_UTUnRegister]
        mov     dword ptr [esi], eax
        mov     eax, 4000h
        push    eax
        lea     eax, ds:[_HaspData_d2a333]
        push    eax
        lea     eax, ds:[_HaspData_d2a41c]
        push    eax
        lea     esi, ds:[_HaspApi_OpenFile]
        call    dword ptr [esi]
        cmp     eax, -1
        jne     L_40354c
        lea     esi, ds:[_HaspPlatformId]
        mov     dword ptr [esi], 0Dh
        jmp     L_4035bc
L_40354c:
        lea     esi, ds:[_HaspPlatformId]
        mov     dword ptr [esi], 0Bh
        push    0
        lea     esi, ds:[_HaspApi_GetModuleHandleA]
        call    dword ptr [esi]
        lea     esi, ds:[_HaspModule]
        mov     dword ptr [esi], eax
        push    0
        push    0
        lea     eax, ds:[_HaspData_d2a93e]
        push    eax
        push    3
        push    2
        lea     eax, ds:[_HaspData_d2a41c]
        push    eax
        lea     esi, ds:[_HaspModule]
        mov     eax, dword ptr [esi]
        push    eax
        lea     esi, ds:[_HaspApi_UTRegister]
        call    dword ptr [esi]
        push    0
        push    2
        lea     esi, ds:[_HaspData_d2a5c4]
        push    esi
        lea     esi, ds:[_HaspData_d2a93e]
        call    dword ptr [esi]
        lea     esi, ds:[_HaspData_d2a5c4]
        cmp     word ptr [esi], 0
        je      L_4035bc
        lea     esi, ds:[_HaspPlatformId]
        mov     dword ptr [esi], 0Ah
L_4035bc:
        push    esi
        push    eax
        lea     esi, ds:[_HaspData_d2a8e2]
        mov     eax, dword ptr ds:[_HaspPlatformId]
        mov     dword ptr [esi], eax
        lea     esi, ds:[_HaspPlatformId]
        mov     dword ptr [esi], 0Ah
        pop     eax
        pop     esi
L_4035d9:
        call    _HaspInstallCallbacks
L_4035de:
        popad
        call    _HaspCodecService
        jb      L_4035ef
        lea     ebp, ds:[_HaspCoreEntry]
        call    dword ptr [ebp]
L_4035ef:
        pushad
        lea     esi, ds:[_HaspData_d2a9a2]
        push    dword ptr [esi]
        lea     esi, ds:[_HaspApi_FreeEnvironmentStringsA]
        call    dword ptr [esi]
        popad
        ret
D_403602 LABEL BYTE
        db      0, 1, 2, 3, 4, 18h, 19h, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh
        db      0Eh, 14h, 1Bh, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Eh
        db      0Fh, 10h, 11h, 12h, 13h, 14h, 21h, 15h, 16h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch, 1Dh
        db      1Eh, 1Fh, 20h, 22h, 28h, 50h
_HaspCall ENDP

; void (ULONG block[2], ULONG *key): 12 rounds of add / xor / data-dependent rotate on two 32-bit halves,
; two round keys per round after two input keys (an RC5-shaped cipher, 26 key words). Optimized compiler output.
; 0x403638 target: _HaspCipherEncrypt
_HaspCipherEncrypt PROC NEAR
        mov     eax, dword ptr [esp+8]
        push    ebx
        push    ebp
        push    esi
        mov     ecx, dword ptr [eax]
        push    edi
        mov     edi, dword ptr [esp+14h]
        lea     ebp, [eax+8]
        mov     dword ptr [esp+14h], 0Ch
        mov     edx, dword ptr [edi+4]
        add     edx, ecx
        mov     ecx, dword ptr [edi]
        mov     dword ptr [edi+4], edx
        mov     edx, dword ptr [eax+4]
        add     ecx, edx
        mov     dword ptr [edi], ecx
L_403662:
        mov     ebx, dword ptr [edi]
        mov     ecx, dword ptr [edi+4]
        mov     esi, ebx
        mov     edx, ebx
        shr     esi, 4
        xor     edx, ecx
        and     esi, 1Fh
        mov     ecx, 20h
        mov     eax, edx
        sub     ecx, esi
        add     ebp, 8
        shr     eax, cl
        mov     ecx, esi
        shl     edx, cl
        mov     ecx, 20h
        or      eax, edx
        mov     edx, dword ptr [ebp-8]
        sub     eax, edx
        mov     edx, eax
        mov     dword ptr [edi+4], eax
        shr     edx, 7
        and     edx, 1Fh
        xor     eax, ebx
        sub     ecx, edx
        mov     esi, eax
        shr     esi, cl
        mov     ecx, edx
        mov     edx, dword ptr [ebp-4]
        shl     eax, cl
        or      esi, eax
        mov     eax, dword ptr [esp+14h]
        add     esi, edx
        dec     eax
        mov     dword ptr [edi], esi
        mov     dword ptr [esp+14h], eax
        jne     L_403662
        pop     edi
        pop     esi
        pop     ebp
        pop     ebx
        ret
_HaspCipherEncrypt ENDP

; The inverse of _HaspCipherEncrypt.
; 0x4036c1 target: _HaspCipherDecrypt
_HaspCipherDecrypt PROC NEAR
        mov     eax, dword ptr [esp+8]
        push    ebx
        push    ebp
        push    esi
        push    edi
        mov     edi, dword ptr [esp+14h]
        lea     ebp, [eax+60h]
        mov     dword ptr [esp+14h], 0Ch
L_4036d8:
        mov     ebx, dword ptr [edi+4]
        mov     edx, dword ptr [edi]
        mov     ecx, dword ptr [ebp+4]
        mov     esi, ebx
        shr     esi, 7
        sub     edx, ecx
        and     esi, 1Fh
        mov     ecx, 20h
        mov     eax, edx
        sub     ecx, esi
        sub     ebp, 8
        shl     eax, cl
        mov     ecx, esi
        shr     edx, cl
        or      eax, edx
        xor     eax, ebx
        mov     dword ptr [edi], eax
        mov     ecx, dword ptr [ebp+8]
        mov     edx, eax
        shr     edx, 4
        lea     esi, [ecx+ebx]
        and     edx, 1Fh
        mov     ecx, 20h
        mov     ebx, esi
        sub     ecx, edx
        shl     ebx, cl
        mov     ecx, edx
        shr     esi, cl
        or      ebx, esi
        xor     ebx, eax
        mov     eax, dword ptr [esp+14h]
        dec     eax
        mov     dword ptr [edi+4], ebx
        mov     dword ptr [esp+14h], eax
        jne     L_4036d8
        mov     eax, dword ptr [esp+18h]
        mov     esi, dword ptr [edi]
        mov     ecx, ebx
        mov     edx, dword ptr [eax+4]
        sub     esi, edx
        mov     dword ptr [edi], esi
        mov     eax, dword ptr [eax]
        sub     ecx, eax
        mov     dword ptr [edi+4], ecx
        pop     edi
        pop     esi
        pop     ebp
        pop     ebx
        ret
_HaspCipherDecrypt ENDP

; int (UCHAR *data, UINT length): services 3Ch and 58h. The key words come from the core (_HaspCoreBlock on the
; first block), 25 more by add / rotate / xor. Blocks of 8 bytes chained by xor (CBC); a short last block
; takes bytes from the block before it. Returns 0.
; 0x40374c target: _HaspEncodeData
_HaspEncodeData PROC NEAR
        sub     esp, 88h
        mov     eax, dword ptr [esp+90h]
        push    ebx
        push    esi
        mov     esi, dword ptr [esp+94h]
        lea     ebx, [eax+7]
        shr     ebx, 3
        and     eax, 7
        mov     dword ptr [esp+18h], ebx
        mov     dword ptr [esp+10h], eax
        jne     L_40377d
        mov     dword ptr [esp+10h], 8
L_40377d:
        push    ebp
        push    edi
        lea     eax, [ebx-1]
        xor     edx, edx
        xor     ecx, ecx
        xor     edi, edi
        test    eax, eax
        mov     dword ptr [esp+14h], edx
        mov     dword ptr [esp+10h], ecx
        mov     dword ptr [esp+1Ch], edi
        jbe     L_40384d
L_40379c:
        mov     ebp, dword ptr [esi]
        xor     ebp, ecx
        mov     ecx, dword ptr [esi+4]
        xor     ecx, edx
        mov     dword ptr [esi], ebp
        test    edi, edi
        mov     dword ptr [esi+4], ecx
        jne     L_40381f
        cmp     ebx, 2
        push    edi
        jbe     L_403812
        lea     eax, [esp+2Ch]
        push    eax
        push    esi
        call    _HaspCoreBlock
        mov     edi, dword ptr [esp+34h]
        add     esp, 0Ch
        mov     dword ptr [esp+30h], edi
        lea     eax, [esp+30h]
        mov     ebx, 19h
L_4037d3:
        mov     ecx, dword ptr [eax]
        mov     edx, dword ptr [esp+2Ch]
        add     ecx, edx
        mov     ebp, edi
        mov     dword ptr [eax+4], ecx
        mov     edx, dword ptr [eax]
        and     edx, 1Fh
        mov     ecx, 20h
        sub     ecx, edx
        add     eax, 4
        shl     ebp, cl
        mov     ecx, edx
        mov     edx, ebp
        mov     ebp, edi
        shr     ebp, cl
        or      edx, ebp
        mov     ebp, dword ptr [esp+34h]
        xor     ebp, edx
        dec     ebx
        mov     dword ptr [esp+34h], ebp
        jne     L_4037d3
        mov     ebx, dword ptr [esp+20h]
        mov     edi, dword ptr [esp+1Ch]
        jmp     L_40382d
L_403812:
        push    0
        push    esi
        call    _HaspCoreBlock
        add     esp, 0Ch
        jmp     L_40382d
L_40381f:
        lea     eax, [esp+30h]
        push    eax
        push    esi
        call    _HaspCipherEncrypt
        add     esp, 8
L_40382d:
        mov     ecx, dword ptr [esi]
        mov     edx, dword ptr [esi+4]
        add     esi, 8
        inc     edi
        lea     eax, [ebx-1]
        mov     dword ptr [esp+10h], ecx
        cmp     edi, eax
        mov     dword ptr [esp+14h], edx
        mov     dword ptr [esp+1Ch], edi
        jb      L_40379c
L_40384d:
        mov     eax, dword ptr [esp+18h]
        xor     edi, edi
        test    eax, eax
        jbe     L_403878
        mov     ebp, esi
        lea     ecx, [esp+10h]
        sub     ebp, ecx
L_40385f:
        mov     cl, byte ptr [edi+esp+10h]
        lea     eax, [edi+esp+10h]
        mov     dl, byte ptr [eax+ebp]
        xor     cl, dl
        inc     edi
        mov     byte ptr [eax], cl
        mov     eax, dword ptr [esp+18h]
        cmp     edi, eax
        jb      L_40385f
L_403878:
        pop     edi
        cmp     ebx, 2
        pop     ebp
        jbe     L_403893
        lea     eax, [esp+28h]
        lea     ecx, [esp+8]
        push    eax
        push    ecx
        call    _HaspCipherEncrypt
        add     esp, 8
        jmp     L_4038b6
L_403893:
        cmp     ebx, 1
        jne     L_4038a5
        mov     edx, dword ptr [esi]
        mov     eax, dword ptr [esi+4]
        mov     dword ptr [esp+8], edx
        mov     dword ptr [esp+0Ch], eax
L_4038a5:
        push    0
        lea     ecx, [esp+0Ch]
        push    0
        push    ecx
        call    _HaspCoreBlock
        add     esp, 0Ch
L_4038b6:
        cmp     ebx, 1
        jbe     L_4038ea
        mov     ecx, dword ptr [esp+10h]
        xor     eax, eax
        test    ecx, ecx
        jbe     L_4038d1
L_4038c5:
        mov     dl, byte ptr [eax+esi-8]
        mov     byte ptr [eax+esi], dl
        inc     eax
        cmp     eax, ecx
        jb      L_4038c5
L_4038d1:
        mov     eax, dword ptr [esp+8]
        mov     ecx, dword ptr [esp+0Ch]
        mov     dword ptr [esi-8], eax
        mov     dword ptr [esi-4], ecx
        pop     esi
        xor     eax, eax
        pop     ebx
        add     esp, 88h
        ret
L_4038ea:
        mov     edx, dword ptr [esp+8]
        mov     eax, dword ptr [esp+0Ch]
        mov     dword ptr [esi], edx
        mov     dword ptr [esi+4], eax
        pop     esi
        xor     eax, eax
        pop     ebx
        add     esp, 88h
        ret
_HaspEncodeData ENDP

; int (UCHAR *data, UINT length): services 3Dh and 59h, the inverse of _HaspEncodeData.
; 0x403902 target: _HaspDecodeData
_HaspDecodeData PROC NEAR
        sub     esp, 90h
        mov     eax, dword ptr [esp+98h]
        push    ebx
        mov     ebx, dword ptr [esp+98h]
        push    ebp
        lea     ebp, [eax+7]
        push    esi
        shr     ebp, 3
        and     eax, 7
        push    edi
        mov     dword ptr [esp+28h], ebp
        mov     dword ptr [esp+20h], eax
        jne     L_403935
        mov     dword ptr [esp+20h], 8
L_403935:
        xor     edx, edx
        cmp     ebp, 1
        mov     dword ptr [esp+14h], edx
        mov     dword ptr [esp+10h], edx
        mov     dword ptr [esp+18h], edx
        mov     dword ptr [esp+1Ch], edx
        jbe     L_403a1e
        lea     eax, [ebp-2]
        xor     esi, esi
        cmp     eax, edx
        mov     dword ptr [esp+24h], esi
        jbe     L_403a1e
        jmp     L_403965
L_403963:
        xor     edx, edx
L_403965:
        mov     eax, dword ptr [ebx]
        mov     ecx, dword ptr [ebx+4]
        cmp     esi, edx
        mov     dword ptr [esp+18h], eax
        mov     dword ptr [esp+1Ch], ecx
        jne     L_4039d5
        push    edx
        lea     edx, [esp+34h]
        push    edx
        push    ebx
        call    _HaspCoreBlock
        mov     esi, dword ptr [esp+3Ch]
        add     esp, 0Ch
        mov     dword ptr [esp+38h], esi
        lea     eax, [esp+38h]
        mov     edi, 19h
L_403996:
        mov     ecx, dword ptr [eax]
        mov     edx, dword ptr [esp+34h]
        add     ecx, edx
        mov     ebp, esi
        mov     dword ptr [eax+4], ecx
        mov     edx, dword ptr [eax]
        and     edx, 1Fh
        mov     ecx, 20h
        sub     ecx, edx
        add     eax, 4
        shl     ebp, cl
        mov     ecx, edx
        mov     edx, ebp
        mov     ebp, esi
        shr     ebp, cl
        or      edx, ebp
        mov     ebp, dword ptr [esp+3Ch]
        xor     ebp, edx
        dec     edi
        mov     dword ptr [esp+3Ch], ebp
        jne     L_403996
        mov     ebp, dword ptr [esp+28h]
        mov     esi, dword ptr [esp+24h]
        jmp     L_4039e3
L_4039d5:
        lea     eax, [esp+38h]
        push    eax
        push    ebx
        call    _HaspCipherDecrypt
        add     esp, 8
L_4039e3:
        mov     ecx, dword ptr [esp+10h]
        mov     edx, dword ptr [ebx]
        mov     eax, dword ptr [ebx+4]
        xor     edx, ecx
        mov     dword ptr [ebx], edx
        mov     edx, dword ptr [esp+14h]
        mov     ecx, dword ptr [esp+1Ch]
        xor     eax, edx
        mov     dword ptr [ebx+4], eax
        mov     eax, dword ptr [esp+18h]
        mov     dword ptr [esp+10h], eax
        add     ebx, 8
        inc     esi
        lea     eax, [ebp-2]
        cmp     esi, eax
        mov     dword ptr [esp+14h], ecx
        mov     dword ptr [esp+24h], esi
        jb      L_403963
        xor     edx, edx
L_403a1e:
        mov     ecx, dword ptr [esp+20h]
        mov     dword ptr [esp+10h], edx
        cmp     ecx, edx
        mov     dword ptr [esp+14h], edx
        jbe     L_403a43
        mov     eax, ecx
        lea     esi, [ebx+8]
        lea     edi, [esp+10h]
        shr     ecx, 2
        rep movsd
        mov     ecx, eax
        and     ecx, 3
        rep movsb
L_403a43:
        cmp     ebp, 1
        jne     L_403a58
        push    edx
        push    edx
        push    ebx
        call    _HaspCoreBlock
        add     esp, 0Ch
        jmp     L_403ae0
L_403a58:
        cmp     ebp, 2
        jne     L_403a6a
        push    edx
        push    edx
        push    ebx
        call    _HaspCoreBlock
        add     esp, 0Ch
        jmp     L_403a7d
L_403a6a:
        lea     ecx, [esp+38h]
        push    ecx
        push    ebx
        call    _HaspCipherDecrypt
        add     esp, 8
        cmp     ebp, 1
        jbe     L_403ae0
L_403a7d:
        mov     edx, dword ptr [ebx]
        mov     esi, dword ptr [esp+10h]
        mov     eax, dword ptr [ebx+4]
        mov     edi, dword ptr [esp+20h]
        xor     esi, edx
        mov     edx, dword ptr [esp+14h]
        xor     edx, eax
        xor     eax, eax
        test    edi, edi
        mov     dword ptr [esp+10h], esi
        mov     dword ptr [esp+14h], edx
        jbe     L_403abe
        mov     ecx, ebx
        lea     edx, [esp+10h]
        sub     ecx, edx
L_403aa8:
        mov     dl, byte ptr [ebx+eax+8]
        lea     esi, [eax+esp+10h]
        inc     eax
        mov     byte ptr [ecx+esi], dl
        mov     dl, byte ptr [esi]
        mov     byte ptr [ebx+eax+7], dl
        cmp     eax, edi
        jb      L_403aa8
L_403abe:
        cmp     ebp, 2
        jne     L_403ad2
        push    0
        push    0
        push    ebx
        call    _HaspCoreBlock
        add     esp, 0Ch
        jmp     L_403ae0
L_403ad2:
        lea     eax, [esp+38h]
        push    eax
        push    ebx
        call    _HaspCipherDecrypt
        add     esp, 8
L_403ae0:
        mov     ecx, dword ptr [esp+18h]
        mov     edx, dword ptr [ebx]
        mov     eax, dword ptr [ebx+4]
        xor     edx, ecx
        mov     dword ptr [ebx], edx
        mov     edx, dword ptr [esp+1Ch]
        xor     eax, edx
        pop     edi
        pop     esi
        mov     dword ptr [ebx+4], eax
        pop     ebp
        xor     eax, eax
        pop     ebx
        add     esp, 90h
        ret
_HaspDecodeData ENDP

; Checks the service (bh) and the buffer, saves the registers of the request, runs _HaspEncodeData or
; _HaspDecodeData. Carry set = handled here; carry clear = the caller passes the request to the core.
; 0x403b03 target: _HaspCodecService
_HaspCodecService PROC NEAR
        call    _HaspCheckService
        jb      _HaspAsm_403b7b
        call    _HaspIsCodecService
        jae     _HaspAsm_403b7c
        call    _HaspCheckCodecBuffer
        jb      _HaspAsm_403b7b
        mov     word ptr ds:[_HaspData_d2a0b8], di
        mov     byte ptr ds:[_HaspData_d2a0ba], bh
        mov     byte ptr ds:[_HaspData_d2a0bb], bl
        mov     word ptr ds:[_HaspData_d2a0bc], cx
        mov     word ptr ds:[_HaspData_d2a0be], dx
        mov     byte ptr ds:[_HaspData_d2a0ba], bh
        cmp     bh, 3Ch
        je      L_403b53
        cmp     bh, 58h
        je      L_403b53
        cmp     bh, 3Dh
        je      L_403b67
        cmp     bh, 59h
        je      L_403b67
L_403b53:
        mov     dword ptr ds:[_HaspSavedEsp], esp
        push    esi
        push    eax
        call    _HaspEncodeData
        add     esp, 8
        xor     ecx, ecx
        jmp     _HaspAsm_403b7b
L_403b67:
        mov     dword ptr ds:[_HaspSavedEsp], esp
        push    esi
        push    eax
        call    _HaspDecodeData
        add     esp, 8
        xor     ecx, ecx
        jmp     _HaspAsm_403b7b
_HaspCodecService ENDP

; 0x403b7b target: _HaspAsm_403b7b
_HaspAsm_403b7b PROC NEAR
        stc
_HaspAsm_403b7b ENDP

; 0x403b7c target: _HaspAsm_403b7c
_HaspAsm_403b7c PROC NEAR
        ret
_HaspAsm_403b7c ENDP

; void (UCHAR block[8], UCHAR *second): sends 8 (or 16) bytes through the core with the saved registers of the
; request and copies the answer back. On an error from the core it restores esp (_HaspSavedEsp) and leaves
; _HaspCodecService directly.
; 0x403b7d target: _HaspCoreBlock
_HaspCoreBlock PROC NEAR
        push    ebp
        mov     ebp, esp
        pushad
        push    es
        push    ds
        mov     ecx, 8
        mov     esi, dword ptr [ebp+8]
        lea     edi, ds:[_HaspBlock]
        rep movsb
        mov     esi, 8
        cmp     dword ptr [ebp+0Ch], 0
        je      L_403ba3
        mov     esi, 10h
L_403ba3:
        mov     di, word ptr ds:[_HaspData_d2a0b8]
        mov     bh, byte ptr ds:[_HaspData_d2a0ba]
        mov     bl, byte ptr ds:[_HaspData_d2a0bb]
        mov     cx, word ptr ds:[_HaspData_d2a0bc]
        mov     dx, word ptr ds:[_HaspData_d2a0be]
        lea     eax, ds:[_HaspBlock]
        push    ebp
        lea     ebp, ds:[_HaspCoreEntry]
        call    dword ptr [ebp]
        cmp     ecx, 0
        je      L_403be1
        mov     esp, dword ptr ds:[_HaspSavedEsp]
        jmp     _HaspAsm_403b7b
L_403be1:
        pop     ebp
        mov     ecx, 8
        lea     esi, ds:[_HaspBlock]
        mov     edi, dword ptr [ebp+8]
        rep movsb
        cmp     dword ptr [ebp+0Ch], 0
        je      L_403c0b
        mov     ecx, 8
        lea     esi, ds:[_HaspBlock]
        add     esi, 8
        mov     edi, dword ptr [ebp+0Ch]
        rep movsb
L_403c0b:
        pop     eax
        mov     ds, eax
        pop     eax
        mov     es, eax
        popad
        pop     ebp
        ret
_HaspCoreBlock ENDP

; Buffer of at least 8 bytes that _HaspCheckPointer accepts, else ecx = -7 / -9 and carry.
; 0x403c14 target: _HaspCheckCodecBuffer
_HaspCheckCodecBuffer PROC NEAR
        cmp     esi, 8
        jae     L_403c3c
        cmp     bh, 58h
        je      L_403c25
        cmp     bh, 59h
        je      L_403c25
        jmp     L_403c2e
L_403c25:
        mov     word ptr ds:[_HaspStatus], 18h
L_403c2e:
        xor     eax, eax
        xor     ebx, ebx
        xor     edx, edx
        mov     ecx, 0FFFFFFF9h
        stc
        jmp     L_403c6f
L_403c3c:
        push    eax
        push    edx
        push    ecx
        push    edi
        mov     edx, eax
        mov     ecx, esi
        mov     eax, 3
        call    _HaspCheckPointer
        pop     edi
        pop     ecx
        pop     edx
        pop     eax
        jae     L_403c6f
        mov     ecx, 0FFFFFFF7h
        cmp     bh, 58h
        je      L_403c65
        cmp     bh, 59h
        je      L_403c65
        jmp     L_403c6e
L_403c65:
        mov     word ptr ds:[_HaspStatus], 18h
L_403c6e:
        stc
L_403c6f:
        ret
_HaspCheckCodecBuffer ENDP

; Carry set if bh is 3Ch, 3Dh, 58h or 59h.
; 0x403c70 target: _HaspIsCodecService
_HaspIsCodecService PROC NEAR
        cmp     bh, 3Ch
        je      L_403c86
        cmp     bh, 3Dh
        je      L_403c86
        cmp     bh, 58h
        je      L_403c86
        cmp     bh, 59h
        je      L_403c86
        clc
        ret
L_403c86:
        stc
        ret
_HaspIsCodecService ENDP

; Service 28h: if the stored status word (_HaspStatus) is not 0, returns it in eax with carry set.
; Services 29h-30h, 34h, 35h, 55h, 58h, 59h, 60h, 64h-66h, 68h, 78h, 79h, 7Dh clear the status word. Else carry clear.
; 0x403c88 target: _HaspCheckService
_HaspCheckService PROC NEAR
        cmp     bh, 28h
        je      L_403ce2
        cmp     bh, 28h
        jb      L_403cdd
        cmp     bh, 30h
        jbe     L_403cda
        cmp     bh, 35h
        je      L_403cda
        cmp     bh, 34h
        je      L_403cda
        cmp     bh, 55h
        je      L_403cda
        cmp     bh, 60h
        je      L_403cda
        cmp     bh, 64h
        je      L_403cda
        cmp     bh, 78h
        je      L_403cda
        cmp     bh, 79h
        je      L_403cda
        cmp     bh, 7Dh
        je      L_403cda
        cmp     bh, 65h
        je      L_403cda
        cmp     bh, 66h
        je      L_403cda
        cmp     bh, 58h
        je      L_403cda
        cmp     bh, 59h
        je      L_403cda
        cmp     bh, 68h
        je      L_403cda
        jmp     L_403cdd
L_403cda:
        clc
        jmp     L_403cde
L_403cdd:
        stc
L_403cde:
        jae     L_403cfc
        jmp     L_403d05
L_403ce2:
        cmp     word ptr ds:[_HaspStatus], 0
        je      L_403d05
        xor     eax, eax
        mov     ax, word ptr ds:[_HaspStatus]
        xor     ebx, ebx
        xor     ecx, ecx
        xor     edx, edx
        stc
        ret
L_403cfc:
        mov     word ptr ds:[_HaspStatus], 0
L_403d05:
        clc
        ret
_HaspCheckService ENDP

; void hasp(int service, int seed, int lptnum, int pass1, int pass2, int *p1, int *p2, int *p3, int *p4): cdecl.
; bh = service, bl = lptnum, eax = seed (*p4 for services >= 32h), ecx = pass1, edx = pass2, edi = *p1, esi = *p2;
; _HaspCall; then *p1 = eax, *p2 = ebx, *p3 = ecx, *p4 = edx. The name is the public one of the HASP API (the exe
; has no symbol). Nothing in the game calls it.
; 0x403d07 target: _hasp
_hasp PROC NEAR
        push    ebp
        mov     ebp, esp
        push    eax
        push    ebx
        push    ecx
        push    edx
        push    edi
        push    esi
        mov     esi, dword ptr [ebp+1Ch]
        mov     edi, dword ptr [esi]
        mov     ebx, 0
        mov     ebx, dword ptr [ebp+8]
        mov     bh, bl
        mov     bl, 0
        add     ebx, dword ptr [ebp+10h]
        mov     eax, dword ptr [ebp+0Ch]
        mov     ecx, dword ptr [ebp+14h]
        mov     edx, dword ptr [ebp+18h]
        cmp     bh, 32h
        jb      L_403d37
        mov     esi, dword ptr [ebp+28h]
        mov     eax, dword ptr [esi]
L_403d37:
        mov     esi, dword ptr [ebp+20h]
        mov     esi, dword ptr [esi]
        push    ebp
        call    _HaspCall
        pop     ebp
        mov     edi, dword ptr [ebp+1Ch]
        mov     dword ptr [edi], eax
        mov     edi, dword ptr [ebp+20h]
        mov     dword ptr [edi], ebx
        mov     edi, dword ptr [ebp+24h]
        mov     dword ptr [edi], ecx
        mov     edi, dword ptr [ebp+28h]
        mov     dword ptr [edi], edx
        pop     esi
        pop     edi
        pop     edx
        pop     ecx
        pop     ebx
        pop     eax
        pop     ebp
        ret
_hasp ENDP

_TEXT ENDS
        END
