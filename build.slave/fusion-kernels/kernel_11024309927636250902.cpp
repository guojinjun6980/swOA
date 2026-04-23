//Feature-sw_code:A1102dyb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11024309927636250902(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11024309927636250902(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11024309927636250902(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
