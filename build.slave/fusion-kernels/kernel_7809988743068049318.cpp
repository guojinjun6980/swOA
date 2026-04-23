//Feature-sw_code:A1102aybA1102*ayfA1102ayf*S2A1102*A1102*A1102dyf*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7809988743068049318(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7809988743068049318(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7809988743068049318(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
