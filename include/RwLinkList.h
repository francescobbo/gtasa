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
#ifdef GTA_PORT // the link is a property of the librw-backed type (port/posix/rw/rwport_base.h: RWP_LINK_OFFSET)
#define rwLLLinkGetData(linkvar, type, entry) ((type*)(((unsigned char*)(linkvar)) - type::_off_##entry()))
#else
#define rwLLLinkGetData(linkvar, type, entry) ((type*)(((unsigned char*)(linkvar)) - offsetof(type, entry)))
#endif
