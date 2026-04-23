//Feature-sw_code:A1112S2A1112A1112abs+*A1112/A1112azf*A1102/A1112azbdzf*A0012*A0012azb/+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_9872960228072659106(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_9872960228072659106(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_9872960228072659106(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
