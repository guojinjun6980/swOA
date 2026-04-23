//Feature-sw_code:A1112dzb
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_12208922653790633934(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_12208922653790633934(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_12208922653790633934(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
