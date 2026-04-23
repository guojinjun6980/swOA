//Feature-sw_code:A1102dxbA1102aybA1102*axbA1102ayb*A1102-dyf+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_12580761429086804727(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_12580761429086804727(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_12580761429086804727(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
