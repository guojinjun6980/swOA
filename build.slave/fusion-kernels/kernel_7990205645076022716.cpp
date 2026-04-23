//Feature-sw_code:A1102A1102*S2A1102A1102*S2/exp*S2A1102A1102*S2/exp*+*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7990205645076022716(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7990205645076022716(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7990205645076022716(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
