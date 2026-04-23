//Feature-sw_code:S2A1112azbS2+*A1112A1102*A1102*/-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2668086296973077183(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2668086296973077183(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2668086296973077183(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
