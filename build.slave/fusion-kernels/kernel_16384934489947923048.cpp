//Feature-sw_code:A1112sinA1112cos+A1112log+A1112exp+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_16384934489947923048(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_16384934489947923048(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_16384934489947923048(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
