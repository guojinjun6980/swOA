//Feature-sw_code:S2A1112S2+*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13095133616550115949(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13095133616550115949(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13095133616550115949(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
