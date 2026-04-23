//Feature-sw_code:A1102A1102log+logA1102log+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_12312923941396381076(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_12312923941396381076(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_12312923941396381076(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
