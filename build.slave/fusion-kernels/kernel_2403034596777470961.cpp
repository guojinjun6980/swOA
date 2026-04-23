//Feature-sw_code:A1112S2S2A1112A1112abs+*A1112S2-*A1102axf/S2A1112A1112abs-*A1112dxf*+*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2403034596777470961(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2403034596777470961(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2403034596777470961(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
