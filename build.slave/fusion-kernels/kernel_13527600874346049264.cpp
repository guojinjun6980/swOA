//Feature-sw_code:A1112S2+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13527600874346049264(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13527600874346049264(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13527600874346049264(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
