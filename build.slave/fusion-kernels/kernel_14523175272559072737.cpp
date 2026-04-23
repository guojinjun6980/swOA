//Feature-sw_code:S2A1112*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14523175272559072737(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14523175272559072737(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14523175272559072737(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
