subroutine external_el()
  use openarray
  use variables
  use config
  implicit none
call g_flag(7)
!call tic("external_el_01")
    elf= elb-2.0*dte*((DXF(AXB(d)*ua)+DYF(AYB(d)*va))-vfluxf)
!call toc("external_el_01")
call g_flag(0)
    call bcond1()

end subroutine external_el
