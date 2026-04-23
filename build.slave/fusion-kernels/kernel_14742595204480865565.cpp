//Feature-sw_code:A1102S2/sqrtA1112axbaxf*S2A1102S2/sqrt-A1112axbaxf*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14742595204480865565(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14742595204480865565(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14742595204480865565(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
