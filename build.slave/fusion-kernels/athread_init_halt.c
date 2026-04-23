#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>

void init_athread() {
  CRTS_init();
  //printf(" this is  athread_init\n");
}

void halt_athread() {
  CRTS_athread_halt();
}

