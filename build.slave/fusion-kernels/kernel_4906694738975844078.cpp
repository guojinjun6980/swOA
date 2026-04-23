//Feature-sw_code:A1102azf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_4906694738975844078(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_4906694738975844078(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_4906694738975844078(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
