#include "BugstarInterface.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "BugstarMessage.h"

// Boundary: the bugstar message buffer CBugstarMessage (0x514c50-0x515090, 0x515470) and CBugstarInterface
// (0x515120-0x5154a0, 0x5154d0-0x5158e0): one object run per units.txt (0x514c50-0x5154c2), with the
// CBugstarInterface methods that were in Cam.cpp moved here (their address run is contiguous).

// 0x514c50
void CBugstarMessage::Func_514c50(const void* data, size_t n) {
    char* p = (char*)operator new(m_size + n);
    memset(p, 0, m_size + n);
    memcpy(p, m_data, m_size);
    memcpy(p + m_size, data, n);
    operator delete(m_data);
    m_size += n;
    m_data = p;
}

// 0x514cb0
void CBugstarMessage::Func_514cb0(int type, const void* data, size_t n) {
    size_t total = n + 8;
    int* f = (int*)operator new(total);
    f[0] = type;
    f[1] = n;
    memcpy(f + 2, data, n);
    char* p = (char*)operator new(m_size + total);
    memset(p, 0, m_size + total);
    memcpy(p, m_data, m_size);
    memcpy(p + m_size, f, total);
    operator delete(m_data);
    m_size += total;
    m_data = p;
    operator delete(f);
}

// 0x514d40
void CBugstarMessage::Func_514d40() {
    if (m_data) {
        operator delete(m_data);
        m_data = 0;
        m_size = 0;
    }
}

// 0x514d90
void CBugstarMessage::Func_514d90(const char* s) { Func_514cb0(0, s, strlen(s)); }

// 0x514dc0
void CBugstarMessage::Func_514dc0(const char* s) { Func_514cb0(6, s, strlen(s)); }

// 0x514df0
void CBugstarMessage::Func_514df0(const char* fmt, ...) {
    char buf[2048];
    va_list args;
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    va_end(args);
    Func_514cb0(9, buf, strlen(buf));
}

// 0x514e40
void CBugstarMessage::Func_514e40(const char* s) { Func_514cb0(10, s, strlen(s)); }

// 0x514e70
void CBugstarMessage::Func_514e70(int v) {
    char buf[2048];
    sprintf(buf, "%d", v);
    Func_514cb0(0xb, buf, strlen(buf));
}

// 0x514ed0
void CBugstarMessage::Func_514ed0(int v) {
    char buf[2048];
    sprintf(buf, "%d", v);
    Func_514cb0(0xc, buf, strlen(buf));
}

// 0x514f30
void CBugstarMessage::Func_514f30(int v) {
    char buf[2048];
    sprintf(buf, "%d", v);
    Func_514cb0(0xe, buf, strlen(buf));
}

// 0x514f90
void CBugstarMessage::Func_514f90(const char* a, const char* b) {
    size_t na = strlen(a);
    size_t nb = strlen(b);
    int total = nb + 8 + na;
    char* f = (char*)operator new(total);
    memcpy(f, &na, sizeof na);
    memcpy(f + 4, a, na);
    memcpy(f + na + 4, &nb, sizeof nb);
    memcpy(f + na + 8, b, nb);
    Func_514cb0(0x11, f, total);
    operator delete(f);
}

// 0x515040
void CBugstarMessage::AppendZeroInt() {
    char* p = (char*)operator new(m_size + 4);
    memset(p, 0, m_size + 4);
    memcpy(p, m_data, m_size);
    memset(p + m_size, 0, sizeof(int));
    operator delete(m_data);
    m_size += 4;
    m_data = p;
}

// 0x515090
void CBugstarMessage::Func_515090(const void* data, size_t n) {
    size_t total = n + 4;
    size_t* f = (size_t*)operator new(total);
    *f = n;
    memcpy(f + 1, data, n);
    char* p = (char*)operator new(m_size + total);
    memset(p, 0, m_size + total);
    memcpy(p, m_data, m_size);
    memcpy(p + m_size, f, total);
    operator delete(m_data);
    m_size += total;
    m_data = p;
    operator delete(f);
}

// 0x515120
CBugstarInterface::CBugstarInterface(CBugstarNetwork* network) { m_network = network; }

// 0x515140
CBugstarInterface::~CBugstarInterface() {}

// 0x515150
void CBugstarInterface::Init() {}

// 0x515160
void CBugstarInterface::Term() {}

// 0x515170
void CBugstarInterface::Func_515170(const void* data, int n) {
    m_network->Send(m_socket, &n, 4);
    m_network->Send(m_socket, data, n);
    int end = 0;
    m_network->Send(m_socket, &end, 4);
}

// 0x5151d0
void CBugstarInterface::Func_5151d0(void** data, int* n) {
    int len = 0;
    m_network->Receive(m_socket, &len, 4);
    if (len) {
        *data = operator new(len);
        *n = len;
        m_network->Receive(m_socket, *data, len);
        m_network->Receive(m_socket, &len, 4);
        if (len) {
            operator delete(*data);
            *data = 0;
            *n = 0;
        }
    }
}

// the value after "key:" (leading blanks skipped, up to the newline) into the field of the key
// 0x515260
void CBugstarInterface::ParseParameterLine(const char* line) {
    char key[100];
    int i = 0;
    int j = 0;
    printf("%s\n", line);
    for (; line[i] != ':'; i++)
        key[i] = line[i];
    key[i++] = 0;
    if (!strcmp(key, "target_ip")) {
        while (line[i] == ' ')
            i++;
        for (const char* p = line + i; *p != '\n' && *p; p++)
            m_targetIp[j++] = *p;
        m_targetIp[j] = 0;
    } else if (!strcmp(key, "target_name")) {
        while (line[i] == ' ')
            i++;
        for (const char* p = line + i; *p != '\n' && *p; p++)
            m_targetName[j++] = *p;
        m_targetName[j] = 0;
    } else if (!strcmp(key, "user_name")) {
        while (line[i] == ' ')
            i++;
        for (const char* p = line + i; *p != '\n' && *p; p++)
            m_userName[j++] = *p;
        m_userName[j] = 0;
    } else if (!strcmp(key, "method")) {
        while (line[i] == ' ')
            i++;
        for (const char* p = line + i; *p != '\n' && *p; p++)
            m_method[j++] = *p;
        m_method[j] = 0;
    }
    printf("%s\n", line);
}

// 0x515470
void CBugstarMessage::Func_515470() {
    if (m_data) {
        operator delete(m_data);
        m_data = 0;
        m_size = 0;
        return;
    }
}

// 0x5154a0 target: ??_GCBugstarInterface@@UAEPAXI@Z

// 0x5154d0
int CBugstarInterface::Func_5154d0(int type, const void* data, int n) {
    m_socket = m_network->Connect(field_8, m_targetIp);
    if (m_socket) {
        int size = 4;
        m_network->Send(m_socket, &size, 4);
        m_network->Send(m_socket, &type, size);
        int end = 0;
        m_network->Send(m_socket, &end, 4);
        m_network->Send(m_socket, &n, 4);
        m_network->Send(m_socket, data, n);
        end = 0;
        m_network->Send(m_socket, &end, 4);
        m_network->Disconnect(m_socket);
        m_socket = 0;
    }
    return 0;
}

// 0x5155b0
void CBugstarInterface::Func_5155b0(float x, float y, float z, const char* grid, const char* name,
                                    const void* image, int imageSize) {
    CBugstarMessage msg;
    msg.Func_514cb0(0, name, strlen(name));
    char buf[2048];
    sprintf(buf, "%d", 1);
    msg.Func_514cb0(0xb, buf, strlen(buf));
    msg.Func_514cb0(10, "SA", 2);
    char num[68];
    sprintf(num, "%f", x);
    msg.Func_514f90("XCoord", "text");
    msg.Func_515090(num, strlen(num));
    msg.AppendZeroInt();
    sprintf(num, "%f", y);
    msg.Func_514f90("YCoord", "text");
    msg.Func_515090(num, strlen(num));
    msg.AppendZeroInt();
    sprintf(num, "%f", z);
    msg.Func_514f90("ZCoord", "text");
    msg.Func_515090(num, strlen(num));
    msg.AppendZeroInt();
    msg.Func_514f90("grid", "text");
    msg.Func_515090(grid, strlen(grid));
    msg.AppendZeroInt();
    msg.Func_514f90("ScreenShot", "image");
    msg.Func_515090(image, imageSize);
    msg.AppendZeroInt();
    Func_5154d0(0, msg.m_data, msg.m_size);
}

// 0x5158e0
void CBugstarInterface::Func_5158e0() {
    char* line = (char*)operator new(100 * sizeof(char));
    FILE* f = fopen("bugstar.cnf", "r");
    if (f) {
        for (int n = 4; n != 0; n--) {
            int i = 0;
            char c;
            do {
                c = (char)fgetc(f);  // 0x856ba5 is fgetc: fgetc.obj holds fgetc, then getc (same bytes), and 0x856c99 follows it (libscan.py "order")
                line[i++] = c;
            } while (c != '\n');
            line[i] = 0;
            ParseParameterLine(line);
        }
        fclose(f);
        operator delete(line);
    }
}
