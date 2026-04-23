//Feature-sw_code:A1112dxbA1102aybA1112*axbA1112ayb*A1102axbaybA1112axbayb*A1112dybA1112dxb+*-dyf+A1112A1102*A1112ayf*axb-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_14930920824767543618(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_14930920824767543618(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_14930920824767543618(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
