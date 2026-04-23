//Feature-sw_code:A1102dzf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13787752801772713226(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13787752801772713226(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13787752801772713226(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
