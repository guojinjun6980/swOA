//Feature-sw_code:A1102ayb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_4089695605558063454(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_4089695605558063454(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_4089695605558063454(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
