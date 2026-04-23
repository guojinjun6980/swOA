//Feature-sw_code:S2A1102*A1102*A1112dxfA1112dxf*A1112dyfA1112dyf*+S1A1112axfayfdybA1112ayfaxfdxb+*A1112axfayfdybA1112ayfaxfdxb+*+sqrt*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2904305052371605897(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2904305052371605897(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2904305052371605897(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
