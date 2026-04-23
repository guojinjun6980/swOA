//Feature-sw_code:A1102A1102+axbA1102*S2A1102A1102+A1102A1102*A1102ayf*axb-S2A1102axb*S2A1102dxb*S2A1102dxbA1102dxb+*+A1102dxb+*+A1102+A1102A1102-+*-A1102A1102+axb/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_17356059520636453398(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_17356059520636453398(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_17356059520636453398(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
