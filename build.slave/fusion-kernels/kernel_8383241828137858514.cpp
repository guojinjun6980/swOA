//Feature-sw_code:A1102A1102*A1102-S2A1102A1102-*A1102S2*/+A1102S2A1102-*S2-/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_8383241828137858514(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_8383241828137858514(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_8383241828137858514(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
