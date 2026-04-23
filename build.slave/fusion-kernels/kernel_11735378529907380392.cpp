//Feature-sw_code:A1112aybA1112azb*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11735378529907380392(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11735378529907380392(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11735378529907380392(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
