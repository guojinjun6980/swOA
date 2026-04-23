//Feature-sw_code:A0012dzbA1112A1112-azbdyb*A1102ayb*-A1102dybA1112A1112-aybdzb*A0012azb*A0012azb*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_11974978034716845838(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_11974978034716845838(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_11974978034716845838(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
