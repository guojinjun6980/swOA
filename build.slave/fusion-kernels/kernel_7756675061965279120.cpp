//Feature-sw_code:S2A1102ayb*A1112*A1102*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7756675061965279120(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7756675061965279120(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7756675061965279120(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
