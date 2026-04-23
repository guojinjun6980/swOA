//Feature-sw_code:A1102S1*A1102axb*S2*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5742318362719794899(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5742318362719794899(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5742318362719794899(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
