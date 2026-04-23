//Feature-sw_code:A1102A1102*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_149332173039792024(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_149332173039792024(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_149332173039792024(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
