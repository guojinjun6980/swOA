//Feature-sw_code:A1112S2A1112A1112abs-*A1112/A1112azf*A1102/A1112azbdzf*A0012*A0012azb/+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_16474014825694923176(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_16474014825694923176(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_16474014825694923176(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
