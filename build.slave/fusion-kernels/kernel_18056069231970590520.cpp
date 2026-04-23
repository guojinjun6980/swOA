//Feature-sw_code:A1102A1102+aybA1102*S2A1102A1102+A1102A1102*A1102axf*ayb+S2A1102ayb*S2A1102dyb*S2A1102dybA1102dyb+*+A1102dyb+*+A1102+A1102A1102-+*-A1102A1102+ayb/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_18056069231970590520(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_18056069231970590520(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_18056069231970590520(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
