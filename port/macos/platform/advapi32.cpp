// The registry as a small store in "~/Library/Application Support/GTA San Andreas/registry.txt", one value per
// line: key path, value name, type, hex data. Keys are matched case-insensitively, as on Windows.
// Seeded with what Windows always has and the game reads: HKCU\Software and the user's "Personal" folder
// (the game keeps "GTA San Andreas User Files" there).
#include "platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace {

struct Value {
    DWORD type;
    std::vector<BYTE> data;
};

std::mutex gLock;
bool gLoaded = false;
std::set<std::string> gKeys;                                 // lower-case full paths
std::map<std::string, std::map<std::string, Value>> gValues;  // key -> lower-case value name -> value

std::string Lower(std::string s) {
    for (char& c : s)
        c = (char)tolower((unsigned char)c);
    return s;
}

std::string StoreDir() {
    const char* home = getenv("HOME");
    return std::string(home ? home : ".") + "/Library/Application Support/GTA San Andreas";
}

void Save() {
    std::string dir = StoreDir();
    for (size_t i = dir.find('/', 1); i != std::string::npos; i = dir.find('/', i + 1))
        mkdir(dir.substr(0, i).c_str(), 0755);
    mkdir(dir.c_str(), 0755);
    FILE* f = fopen((dir + "/registry.txt").c_str(), "w");
    if (!f)
        return;
    for (const std::string& k : gKeys)
        fprintf(f, "%s\n", k.c_str());
    for (auto& kv : gValues)
        for (auto& v : kv.second) {
            fprintf(f, "%s\t%s\t%u\t", kv.first.c_str(), v.first.c_str(), v.second.type);
            for (BYTE b : v.second.data)
                fprintf(f, "%02x", b);
            fputc('\n', f);
        }
    fclose(f);
}

void AddKeyAndParents(const std::string& k) {
    for (size_t i = k.find('\\'); i != std::string::npos; i = k.find('\\', i + 1))
        gKeys.insert(k.substr(0, i));
    gKeys.insert(k);
}

void Load() {
    if (gLoaded)
        return;
    gLoaded = true;
    AddKeyAndParents("hkcu\\software");
    AddKeyAndParents("hklm\\software");
    const char* home = getenv("HOME");
    std::string personal = std::string(home ? home : ".") + "/Documents";
    std::string shell = "hkcu\\software\\microsoft\\windows\\currentversion\\explorer\\shell folders";
    AddKeyAndParents(shell);
    gValues[shell]["personal"] = Value{REG_SZ, std::vector<BYTE>(personal.begin(), personal.end() + 1)};
    gValues[shell]["personal"].data.back() = 0;

    FILE* f = fopen((StoreDir() + "/registry.txt").c_str(), "r");
    if (!f)
        return;
    char line[8192];
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\n")] = 0;
        char* t1 = strchr(line, '\t');
        if (!t1) {
            if (*line)
                AddKeyAndParents(line);
            continue;
        }
        *t1 = 0;
        char* t2 = strchr(t1 + 1, '\t');
        if (!t2)
            continue;
        *t2 = 0;
        char* t3 = strchr(t2 + 1, '\t');
        if (!t3)
            continue;
        *t3 = 0;
        Value v;
        v.type = (DWORD)strtoul(t2 + 1, NULL, 10);
        for (char* p = t3 + 1; p[0] && p[1]; p += 2) {
            char hx[3] = {p[0], p[1], 0};
            v.data.push_back((BYTE)strtoul(hx, NULL, 16));
        }
        AddKeyAndParents(line);
        gValues[line][t1 + 1] = v;
    }
    fclose(f);
}

// HKEY: a root constant or a heap string with the full path
struct OpenKey {
    std::string path;
};

std::string KeyPath(HKEY k) {
    uintptr_t v = (uintptr_t)k;
    if (v == 0x80000000u)
        return "hkcr";
    if (v == 0x80000001u)
        return "hkcu";
    if (v == 0x80000002u)
        return "hklm";
    if (v == 0x80000003u)
        return "hku";
    return ((OpenKey*)k)->path;
}

bool IsRoot(HKEY k) { return ((uintptr_t)k & 0xfffffff0u) == 0x80000000u; }

std::string Join(HKEY k, LPCSTR sub) {
    std::string p = KeyPath(k);
    if (sub && *sub)
        p += "\\" + Lower(sub);
    while (!p.empty() && p.back() == '\\')
        p.pop_back();
    return p;
}

}  // namespace

extern "C" {

LONG RegOpenKeyExA(HKEY root, LPCSTR sub, DWORD, DWORD, HKEY* out) {
    std::lock_guard<std::mutex> l(gLock);
    Load();
    std::string p = Join(root, sub);
    if (!gKeys.count(p))
        return ERROR_FILE_NOT_FOUND;
    *out = (HKEY) new OpenKey{p};
    return ERROR_SUCCESS;
}

LONG RegCreateKeyExA(HKEY root, LPCSTR sub, DWORD, LPSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, HKEY* out,
                     LPDWORD disposition) {
    std::lock_guard<std::mutex> l(gLock);
    Load();
    std::string p = Join(root, sub);
    bool existed = gKeys.count(p) != 0;
    if (!existed) {
        AddKeyAndParents(p);
        Save();
    }
    if (disposition)
        *disposition = existed ? 2 /* REG_OPENED_EXISTING_KEY */ : 1 /* REG_CREATED_NEW_KEY */;
    *out = (HKEY) new OpenKey{p};
    return ERROR_SUCCESS;
}

LONG RegQueryValueExA(HKEY k, LPCSTR name, LPDWORD, LPDWORD type, LPBYTE data, LPDWORD size) {
    std::lock_guard<std::mutex> l(gLock);
    Load();
    auto kv = gValues.find(KeyPath(k));
    if (kv == gValues.end())
        return ERROR_FILE_NOT_FOUND;
    auto v = kv->second.find(Lower(name ? name : ""));
    if (v == kv->second.end())
        return ERROR_FILE_NOT_FOUND;
    if (type)
        *type = v->second.type;
    DWORD n = (DWORD)v->second.data.size();
    if (data) {
        if (!size || *size < n) {
            if (size)
                *size = n;
            return 234;  // ERROR_MORE_DATA
        }
        memcpy(data, v->second.data.data(), n);
    }
    if (size)
        *size = n;
    return ERROR_SUCCESS;
}

LONG RegSetValueExA(HKEY k, LPCSTR name, DWORD, DWORD type, const BYTE* data, DWORD size) {
    std::lock_guard<std::mutex> l(gLock);
    Load();
    gValues[KeyPath(k)][Lower(name ? name : "")] = Value{type, std::vector<BYTE>(data, data + size)};
    Save();
    return ERROR_SUCCESS;
}

LONG RegCloseKey(HKEY k) {
    if (!IsRoot(k))
        delete (OpenKey*)k;
    return ERROR_SUCCESS;
}

}  // extern "C"
