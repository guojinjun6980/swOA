//Feature-sw_code:A1102aybA1102*ayfA1102ayf*S1A1102*A1102*A1102dyf*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2895507310617246303(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2895507310617246303(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2895507310617246303(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
