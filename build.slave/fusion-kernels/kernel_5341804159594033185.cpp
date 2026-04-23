//Feature-sw_code:A1112A1102*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5341804159594033185(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5341804159594033185(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5341804159594033185(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
