//Feature-sw_code:A0012A1102axbA1112*dxfA1102aybA1112*dyf+A1102A1102-S2/+*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_17675233011309389831(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_17675233011309389831(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_17675233011309389831(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
