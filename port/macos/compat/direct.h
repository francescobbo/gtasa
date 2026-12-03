#pragma once
#include <unistd.h>
extern "C" {
char* _getcwd(char* buf, int size);
int _chdir(const char* path);
int _mkdir(const char* path);
}
