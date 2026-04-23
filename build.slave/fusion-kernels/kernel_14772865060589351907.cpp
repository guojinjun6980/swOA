//Feature-sw_code:A1102aybA1112*ayfA1112ayf*A1102A1112*S2*A1112dyf*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14772865060589351907(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14772865060589351907(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14772865060589351907(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
