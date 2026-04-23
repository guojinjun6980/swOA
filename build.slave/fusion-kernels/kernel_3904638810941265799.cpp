//Feature-sw_code:S2A1112*S2*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_3904638810941265799(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_3904638810941265799(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_3904638810941265799(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
