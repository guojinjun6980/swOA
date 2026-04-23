//Feature-sw_code:A1112A1102-A1102A1102+S2A1102ayb*/+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13005850972175828160(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13005850972175828160(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13005850972175828160(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
