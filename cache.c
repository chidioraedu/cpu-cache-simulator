// Trace-driven cache simulator. Input: one hexadecimal byte address per line.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
enum { LINES=512, BLOCK=64 };
typedef struct { uint64_t tag, last; } Line;
static Line cache[LINES];

int main(int argc, char **argv) {
    int ways = argc==2 ? atoi(argv[1]) : 0;
    if (ways<=0 || LINES%ways) {
        fprintf(stderr,"Choose a positive divisor of 512 for associativity.\n");
        return 2;
    }
    int sets=LINES/ways;
    uint64_t addr, accesses=0, hits=0;
    int result;
    while ((result=scanf("%" SCNx64,&addr))==1) {
        ++accesses;
        uint64_t block=addr/BLOCK, tag=block/sets;
        Line *set=&cache[(block%sets)*ways], *victim=set;
        for (int i=0; i<ways; i++) {
            // A zero timestamp marks an unused line.
            if (set[i].last && set[i].tag==tag) {
                hits++;
                victim=&set[i];
                break;
            }
            if (set[i].last < victim->last) victim=&set[i];
        }
        *victim=(Line){tag,accesses};
    }
    if (result!=EOF || !accesses) return 2;
    printf("%" PRIu64 " %" PRIu64 "\n",hits,accesses-hits);
    return 0;
}
