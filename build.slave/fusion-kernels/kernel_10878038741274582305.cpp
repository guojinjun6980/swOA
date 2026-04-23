//Feature-sw_code:A1112abs
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10878038741274582305(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10878038741274582305(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10878038741274582305(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
