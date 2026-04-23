//Feature-sw_code:A1102A1102*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11078693922887474255(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11078693922887474255(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11078693922887474255(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
