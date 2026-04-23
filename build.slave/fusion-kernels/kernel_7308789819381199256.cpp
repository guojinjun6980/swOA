//Feature-sw_code:A1112ayb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7308789819381199256(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7308789819381199256(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7308789819381199256(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
