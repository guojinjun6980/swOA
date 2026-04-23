//Feature-sw_code:A1112dxb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10712292327300281438(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10712292327300281438(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10712292327300281438(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
