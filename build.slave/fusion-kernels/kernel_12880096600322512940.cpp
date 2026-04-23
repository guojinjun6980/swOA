//Feature-sw_code:A1102axbA1112*S2A1112A1112+A1102A1102*A1112ayf*axb-S2A1102axb*A1102A1102+dxbA1102dxbS2*+*S2*+A1112dzf-*-A1102/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_12880096600322512940(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_12880096600322512940(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_12880096600322512940(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
