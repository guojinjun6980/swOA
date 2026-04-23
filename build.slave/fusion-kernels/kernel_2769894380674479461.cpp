//Feature-sw_code:S2A1102S2S2A1102/sqrt*A1102A1102-*+*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2769894380674479461(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2769894380674479461(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2769894380674479461(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
