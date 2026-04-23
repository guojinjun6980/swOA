//Feature-sw_code:A1112S2S2A1112*A1112/-S2S2A1112*A1112A1112*/-*sqrt/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_18070178787332596206(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_18070178787332596206(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_18070178787332596206(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
