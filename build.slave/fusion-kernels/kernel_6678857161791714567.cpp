//Feature-sw_code:A1102aybA1102axfaybA1102axfayb*A1102A1102*+sqrt*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_6678857161791714567(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_6678857161791714567(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_6678857161791714567(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
