//Feature-sw_code:A1112S2S2A1112A1112abs-*A1112A1112-*A1102ayb/S2A1112A1112abs+*A1112dyb*+*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5425075240490291438(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5425075240490291438(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5425075240490291438(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
