//Feature-sw_code:A1102dzb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2084384934046831942(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2084384934046831942(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2084384934046831942(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
