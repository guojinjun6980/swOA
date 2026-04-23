//Feature-sw_code:A1112A1102*S2+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_17572185407420011884(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_17572185407420011884(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_17572185407420011884(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
