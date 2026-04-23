//Feature-sw_code:A1102S2A1102axbA1102*dxfA1102aybA1102*dyf+A1102-*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_1406632355128019739(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_1406632355128019739(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_1406632355128019739(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
