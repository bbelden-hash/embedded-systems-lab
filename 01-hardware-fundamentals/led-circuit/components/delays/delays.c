#include "delays.h"

/*
    why volatile?
    compiler must preserve the volatile accesses to i, eliminates the possibility of eliminating the loop entirely

    body is empty?
    the processor still has work to do because loop's control logic -- each iteration requires CPU instructions
    each instruction takes time to execute

    creating the delay: consuming processor cycles without performing useful application work
*/

void software_delay(uint32_t iterations) {

    for (volatile uint32_t i = 0; i < iterations; i++) {
        // intentionally empty
    }
}