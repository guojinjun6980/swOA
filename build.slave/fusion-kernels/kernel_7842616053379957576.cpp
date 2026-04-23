//Feature-sw_code:A1102A1102cos+cosA1102cos+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7842616053379957576(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7842616053379957576(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7842616053379957576(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
