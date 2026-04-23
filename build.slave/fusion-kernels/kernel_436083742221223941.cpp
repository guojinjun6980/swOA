//Feature-sw_code:A1102A1102exp+expA1102exp+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_436083742221223941(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_436083742221223941(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_436083742221223941(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
