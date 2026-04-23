//Feature-sw_code:A1102S2A1102*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7666798020544911213(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7666798020544911213(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7666798020544911213(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
