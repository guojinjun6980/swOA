//Feature-sw_code:A1102sinA1102cos+A1102log+A1102exp+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10684813919188201429(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10684813919188201429(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10684813919188201429(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
