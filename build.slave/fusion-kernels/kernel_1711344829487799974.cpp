//Feature-sw_code:A1112S2S2A1112A1112abs+*A1112A1112-*A1102axf/S2A1112A1112abs-*A1112dxf*A1102*A1102axf/+*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_1711344829487799974(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_1711344829487799974(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_1711344829487799974(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
