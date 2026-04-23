//Feature-sw_code:S2A1112S2*A1112*+S2S2A1112*-/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_4181240233776583252(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_4181240233776583252(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_4181240233776583252(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
