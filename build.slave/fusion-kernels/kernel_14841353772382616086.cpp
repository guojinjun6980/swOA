//Feature-sw_code:A1102axbA1102*aybA1102axb*A1102axbaybA1102aybaxb*A1102dybA1102dxb+*-dxfA1102dyb+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14841353772382616086(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14841353772382616086(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14841353772382616086(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
