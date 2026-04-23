//Feature-sw_code:S2S2A1112*+S2A1112*-S2A1112*+S2A1112*-S2A1112*A1112*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2998007382017772732(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2998007382017772732(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2998007382017772732(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
