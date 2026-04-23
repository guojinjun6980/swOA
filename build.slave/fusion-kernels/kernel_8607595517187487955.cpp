//Feature-sw_code:A1112S2S2A1112A1112abs-*S2A1112-*A1102axb/S2A1112A1112abs+*A1112dxb*+*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_8607595517187487955(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_8607595517187487955(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_8607595517187487955(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
