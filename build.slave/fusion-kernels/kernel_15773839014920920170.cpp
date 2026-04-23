//Feature-sw_code:A0002S2/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_15773839014920920170(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_15773839014920920170(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_15773839014920920170(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
