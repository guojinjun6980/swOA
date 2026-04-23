//Feature-sw_code:A1112ayf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_1351654315795080451(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_1351654315795080451(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_1351654315795080451(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
