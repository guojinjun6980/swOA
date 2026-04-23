//Feature-sw_code:A1102A1102-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_15777227199745514466(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_15777227199745514466(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_15777227199745514466(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
