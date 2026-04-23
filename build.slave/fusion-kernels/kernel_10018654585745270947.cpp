//Feature-sw_code:A1102axbA1112*aybA1112axb*A1102axbaybA1112axbayb*A1112dybA1112dxb+*-dxfA1112dyb+A1112A1102*A1112axf*ayb+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10018654585745270947(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10018654585745270947(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10018654585745270947(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
