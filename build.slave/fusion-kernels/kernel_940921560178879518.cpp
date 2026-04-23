//Feature-sw_code:S2A0012A1112*A1102*-*S2*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_940921560178879518(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_940921560178879518(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_940921560178879518(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
