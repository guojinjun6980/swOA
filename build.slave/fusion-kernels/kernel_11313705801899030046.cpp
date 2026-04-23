//Feature-sw_code:A1112axbA1112azb*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11313705801899030046(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11313705801899030046(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11313705801899030046(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
