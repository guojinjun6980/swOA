//Feature-sw_code:A1102dxf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5957403211722286006(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5957403211722286006(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5957403211722286006(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
