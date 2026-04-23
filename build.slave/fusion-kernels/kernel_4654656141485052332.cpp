//Feature-sw_code:A1102S2/sqrtA1112aybayf*S2A1102S2/sqrt-A1112aybayf*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_4654656141485052332(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_4654656141485052332(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_4654656141485052332(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
