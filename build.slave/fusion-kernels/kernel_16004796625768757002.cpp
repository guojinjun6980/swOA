//Feature-sw_code:A1102axbA1102*axfA1102axf*S2A1102*A1102*A1102dxf*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_16004796625768757002(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_16004796625768757002(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_16004796625768757002(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
