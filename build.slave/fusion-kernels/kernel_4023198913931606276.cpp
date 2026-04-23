//Feature-sw_code:A1102S2*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_4023198913931606276(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_4023198913931606276(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_4023198913931606276(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
