//Feature-sw_code:A1112A0012A0012*A1102*A1102*/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_17600160524251074110(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_17600160524251074110(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_17600160524251074110(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
