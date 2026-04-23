//Feature-sw_code:S2A1112dzb*A1102/-S2A1112A1112*azb/+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_6269904581008346741(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_6269904581008346741(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_6269904581008346741(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
