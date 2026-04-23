//Feature-sw_code:A1112A1112sin+sinA1112sin+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10814910237974097448(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10814910237974097448(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10814910237974097448(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
