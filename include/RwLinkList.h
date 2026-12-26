#pragma once
// RenderWare's intrusive doubly linked list (RW SDK, batypes.h).
struct RwLLLink {
    RwLLLink* next;
    RwLLLink* prev;
}; // RW SDK
struct RwLinkList {
    RwLLLink link;
}; // RW SDK
// the object that embeds the link (RW SDK: rwLLLinkGetData)
#define rwLLLinkGetData(linkvar, type, entry) ((type*)(((unsigned char*)(linkvar)) - offsetof(type, entry)))
