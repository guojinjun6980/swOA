#include "common.h"
subroutine internal_update()
  use openarray
  use config
  use variables
  implicit none
!call g_flag(3)
  egb = egf
  etb = et
  et = etf
  dt = h + et

  dhb = etb + h
  utb = utf
  vtb = vtf
  vfluxb = vfluxf
!call g_flag(0)  
end subroutine internal_update
