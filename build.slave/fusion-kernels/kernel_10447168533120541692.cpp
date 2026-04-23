//Feature-sw_code:A1102A1102S2-/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10447168533120541692(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10447168533120541692(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10447168533120541692(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
