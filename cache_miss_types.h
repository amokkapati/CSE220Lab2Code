#ifndef CACHE_MISS_TYPES
#define CACHE_MISS_TYPES

#ifdef __cplusplus
extern "C" {
#endif

void cache_miss_init(unsigned long cache_size, unsigned int line_size);
void cache_miss_access(unsigned long line_addr);

#ifdef __cplusplus
}
#endif

#endif
