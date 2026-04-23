//Feature-sw_code:A1102axbaybA1102aybaxb*A1102dybA1102dxb+*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_677570178439262390(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_677570178439262390(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_677570178439262390(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
