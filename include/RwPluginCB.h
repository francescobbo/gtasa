#pragma once
// RenderWare 3.6 plugin callback (object, offset, size), as taken by the *RegisterPlugin functions:
// (size, id, ctor, dtor, copy). The register calls are RW library code, declared in the units by address.
typedef void* (*PluginCB)(void* obj, int offset, int size);
