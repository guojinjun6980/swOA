//Feature-sw_code:A1102ayf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_6445537973773182461(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_6445537973773182461(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_6445537973773182461(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
