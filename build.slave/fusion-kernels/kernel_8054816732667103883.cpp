//Feature-sw_code:A1112S2S2A1112A1112abs+*A1112A1112-*A1102ayf/S2A1112A1112abs-*A1112dyf*+*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_8054816732667103883(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_8054816732667103883(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_8054816732667103883(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
