//Feature-sw_code:S2S2A1112*+S2A1112S2+*+S2A1112S2+*A1112S2+*-S2A1112S2+S2-*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_167483268786796797(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_167483268786796797(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_167483268786796797(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
