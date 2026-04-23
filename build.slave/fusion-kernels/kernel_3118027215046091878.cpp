//Feature-sw_code:S2S2A1102*S2/log/S2S2A1102*S2/log/*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_3118027215046091878(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_3118027215046091878(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_3118027215046091878(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
