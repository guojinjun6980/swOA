//Feature-sw_code:A1102azb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5144395608452129770(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5144395608452129770(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5144395608452129770(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
