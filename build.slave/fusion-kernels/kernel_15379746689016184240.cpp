//Feature-sw_code:A0012A1102ayb*A1112A1112-dyb*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_15379746689016184240(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_15379746689016184240(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_15379746689016184240(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
