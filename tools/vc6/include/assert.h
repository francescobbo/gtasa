#undef assert
#ifdef NDEBUG
#define assert(e) ((void)0)
#else
void __cdecl _assert(void *, void *, unsigned);
#define assert(e) (void)((e) || (_assert(#e, __FILE__, __LINE__), 0))
#endif
