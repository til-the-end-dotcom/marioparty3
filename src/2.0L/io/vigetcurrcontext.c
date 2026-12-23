#include "common.h"
#include "PR/viint.h"

extern __OSViContext *__osViDevCurr;

__OSViContext *__osViGetCurrentContext(void) {
    return __osViDevCurr;
}
