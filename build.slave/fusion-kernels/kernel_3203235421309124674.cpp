//Feature-sw_code:A1102axbA1102*aybA1102axb*A1102-dxfA1102dyb+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_3203235421309124674(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_3203235421309124674(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_3203235421309124674(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
