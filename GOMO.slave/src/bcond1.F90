#include "common.h"

subroutine bcond1()
  use openarray
  use variables
  use config
  implicit none
    
!call tic("external_el_02")
  call set(sub(elf,  1 , ':'), sub(elf, 2   , ':'))
!call toc("external_el_02")
!call tic("external_el_03")
  call set(sub(elf,  im, ':'), sub(elf, imm1, ':'))
!call toc("external_el_03")
!call tic("external_el_04")
  call set(sub(elf, ':',  1 ), sub(elf, ':' ,  2 ))
!call toc("external_el_04")
!call tic("external_el_05")
  call set(sub(elf, ':',  jm), sub(elf, ':' , jmm1))
!call toc("external_el_05")
!call tic("external_el_06")
  elf=elf*fsm
!call toc("external_el_06")

end subroutine bcond1
