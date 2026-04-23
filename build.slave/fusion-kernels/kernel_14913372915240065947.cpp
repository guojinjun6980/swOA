//Feature-sw_code:A1102A1112*S2A1102axbA1112axb*A1112*A1112axbA1102axb*S2*A1112dxb*A1102*-dxfA1102aybA1112ayb*A1112*A1112aybA1102ayb*S2*A1112dyb*A1102*-dyf+A1112dzf-*-A1102/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14913372915240065947(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14913372915240065947(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14913372915240065947(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
