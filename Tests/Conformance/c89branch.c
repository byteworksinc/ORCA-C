/* The two halves of the long share a branch target. Keep the second
   operand near the short-branch limit to exercise branch inversion. */
#pragma optimize 39
#pragma memorymodel 1
#include <stdio.h>

volatile unsigned count;

int test(unsigned long v) {
    if ((count == 65535U ? 0UL : v) &&
        (count++, count++, count++, count++, count++, count++,
         count++, count++, count++, count++, count++, count++,
         count++, count++, count++, count++, count++, count != 65535U))
        return 1;
    return 0;
}

int main(void) {
    if (test(0) || !test(1) || !test(65536UL) || count != 34) {
        puts("Failed Conformance Test c89branch");
        return 1;
    }
    puts("Passed Conformance Test c89branch");
    return 0;
}
