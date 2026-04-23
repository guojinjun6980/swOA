//Feature-sw_code:S2A1102axb*A1112*A1102*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_4064066695173842015(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_4064066695173842015(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_4064066695173842015(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
