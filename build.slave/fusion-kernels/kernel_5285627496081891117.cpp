//Feature-sw_code:A1112S2/A1102*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5285627496081891117(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5285627496081891117(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5285627496081891117(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
