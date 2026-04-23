//Feature-sw_code:A1102axfA1102axf*A1102ayfA1102ayf*+sqrtS2*S2*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13054536613402403077(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13054536613402403077(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13054536613402403077(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
