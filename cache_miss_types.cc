#include "cache_miss_types.h"

#include <cstdio>
#include <list>
#include <unordered_map>
#include <unordered_set>

static unsigned long num_lines = 0;
static std::list<unsigned long> LRU_LIST;
static std::unordered_map<unsigned long, std::list<unsigned long>::iterator> LRU_MAP;
static std::unordered_set<unsigned long> SEEN_SET;

static long long compulsory = 0;
static long long capacity = 0;
static long long conflict = 0;

struct PrintMissTypes {
    ~PrintMissTypes() {
        if (compulsory == 0 && capacity == 0 && conflict == 0){
            return;
        }

        FILE* f = fopen("cache_3c.stat.csv", "w");
        if (!f){
            f = stderr;
        }

        fprintf(f, "miss_type,count\n");
        fprintf(f, "compulsory,%lld\n", compulsory);
        fprintf(f, "capacity,%lld\n", capacity);
        fprintf(f, "conflict,%lld\n", conflict);

        if (f != stderr){
            fclose(f);
        }
    }
};

static PrintMissTypes miss_printer;

static bool check_hit(unsigned long line_addr) {
    // check if address already exists in the cache
    auto addr = LRU_MAP.find(line_addr);

    // if we have a hit
    if (addr != LRU_MAP.end()) {
        // erase the address from the end and push it the front
        LRU_LIST.erase(addr->second);
        LRU_LIST.push_front(line_addr);
        addr->second = LRU_LIST.begin();
        return true;
    }

    // if we missed and cache is full
    if (LRU_LIST.size() >= num_lines && !LRU_LIST.empty()) {
        // remove the address at the back of the list and evict
        unsigned long back = LRU_LIST.back();
        LRU_LIST.pop_back();
        LRU_MAP.erase(back);
        LRU_LIST.push_front(line_addr);
        LRU_MAP[line_addr] = LRU_LIST.begin();
        return false;
    }

    // if cache is not full, insert at the front normally
    if (LRU_LIST.size() < num_lines) {
        LRU_LIST.push_front(line_addr);
        LRU_MAP[line_addr] = LRU_LIST.begin();
        return false;
    }
    return false;
}

extern "C" void cache_miss_init(unsigned long cache_size, unsigned int line_size) {
    SEEN_SET.clear();
    LRU_LIST.clear();
    LRU_MAP.clear();

    compulsory = 0;
    capacity = 0;
    conflict = 0;

    num_lines = cache_size / line_size;
}

extern "C" void cache_miss_access(unsigned long line_addr) {
    // has this address been seen before
    bool not_seen;
    if (SEEN_SET.find(line_addr) == SEEN_SET.end()) {
        not_seen = true;
    } else {
        not_seen = false;
    }

    // if its a first time access, then we know miss is compulsory
    if (not_seen) {
        SEEN_SET.insert(line_addr);
        check_hit(line_addr);
        compulsory++;
        return;
    }

    // Otherwise if its been seen before
    else{
        // if we have a cache miss, we know its capacity
        if (!check_hit(line_addr)){
            capacity++;
        }
        // otherwise its a cache hit, conflict miss
        else{
            conflict++;
        }
    }
    
}
