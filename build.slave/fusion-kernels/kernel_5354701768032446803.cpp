//Feature-sw_code:A1102S1*A1102ayb*S2*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5354701768032446803(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5354701768032446803(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5354701768032446803(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
