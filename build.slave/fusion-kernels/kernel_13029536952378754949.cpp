//Feature-sw_code:A1112S2*A1112axfdzbA1112axfdzb*A1112ayfdzbA1112ayfdzb*+*A1102A1102*/S2A1112*A1112*-A1112A1112*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13029536952378754949(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13029536952378754949(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13029536952378754949(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
