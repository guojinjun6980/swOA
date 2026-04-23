//Feature-sw_code:A1112A0012*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14171480367845884996(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14171480367845884996(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14171480367845884996(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
