//Feature-sw_code:A1102aybA1112*S2A1112A1112+A1102A1102*A1112axf*ayb+S2A1102ayb*A1102A1102+dybA1102dybS2*+*S2/+A1112dzf-*-A1102/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_18092185543702176767(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_18092185543702176767(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_18092185543702176767(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
