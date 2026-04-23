//Feature-sw_code:A1112dzf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_18038328267084101681(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_18038328267084101681(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_18038328267084101681(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
