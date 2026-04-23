//Feature-sw_code:A1112dxf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_1801689973333984248(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_1801689973333984248(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_1801689973333984248(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
