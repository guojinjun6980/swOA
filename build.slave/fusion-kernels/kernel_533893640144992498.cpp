//Feature-sw_code:A1102axbA1112*axfA1112axf*A1102A1112*S2*A1112dxf*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_533893640144992498(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_533893640144992498(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_533893640144992498(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
