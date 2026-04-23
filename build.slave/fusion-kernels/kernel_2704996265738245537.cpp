//Feature-sw_code:S2A1102A1102+*A1112+A1102*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2704996265738245537(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2704996265738245537(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2704996265738245537(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
