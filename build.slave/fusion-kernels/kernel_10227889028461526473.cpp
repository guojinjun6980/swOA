//Feature-sw_code:A1102dxbA1102aybA1102*axbA1102ayb*A1102axbaybA1102aybaxb*A1102dybA1102dxb+*-dyf+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_10227889028461526473(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_10227889028461526473(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_10227889028461526473(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
