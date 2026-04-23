#include "common.h"

subroutine read_init(fnc)
  use openarray
  use variables
  use config
  use openarray
  use mpi
  implicit none
  character(len=*) :: fnc
  integer :: ii, ierr,i,j,k
  real*8, allocatable :: tmp_z1(:,:,:), &
       tmp_zz1(:,:,:), tmp_dz1(:,:,:), &
       tmp_dzz1(:,:,:), RR3(:,:,:)
  type(array) :: AA
  type(array) :: tmp_eleeln
  
  if(get_rank() == 0) &
       print*, "start reading init variables..."

  !print *,__FILE__,__LINE__
  z       = load(trim(fnc)//"z.nc",'z');
  zz      = load(trim(fnc)//"zz.nc",'zz');
  dz      = load(trim(fnc)//"dz.nc",'dz');
  dzz     = load(trim(fnc)//"dzz.nc",'dzz');

 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  !print *,__FILE__,__LINE__
  !covert the distributed array object to local array
  allocate(z1(kb), zz1(kb), dz1(kb), dzz1(kb))

  !print *,__FILE__,__LINE__
  allocate(tmp_z1(1,1,kb), tmp_zz1(1,1,kb), &
       tmp_dz1(1,1,kb), tmp_dzz1(1,1,kb))
  
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  !print *,__FILE__,__LINE__
  tmp_z1   = z
  tmp_zz1  = zz
  tmp_dz1  = dz
  tmp_dzz1 = dzz

 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  !print *,__FILE__,__LINE__
  tmpdzz=dzz
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  call set(sub(tmpdzz,':',':',[2,kbm1]),sub(dzz,':',':',[1,kbm2]))

 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  !stencil must be correctly set!
  z1   = tmp_z1(1,1,:)
  zz1  = tmp_zz1(1,1,:)
  dz1  = tmp_dz1(1,1,:)
  dzz1 = tmp_dzz1(1,1,:)
call sleep(1)
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  !print *,__FILE__,__LINE__
  !z_3d  = rep(z,im,jm,1);
  z_3d  = z*mat_ones 

  !print *,__FILE__,__LINE__
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  dx      = load(trim(fnc)//"dx.nc",'dx')       ; !call disp(dx, 'dx = ')
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  dy      = load(trim(fnc)//"dy.nc",'dy')       ; !call disp(dy, 'dy = ')
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  cor     = load(trim(fnc)//"cor.nc",'cor')      ; !call disp(cor, 'cor = ')
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  h       = load(trim(fnc)//"h.nc",'h')        ;
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  fsm     = load(trim(fnc)//"fsm.nc",'fsm')      ;
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  dum     = load(trim(fnc)//"dum.nc",'dum')      ;
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  dvm     = load(trim(fnc)//"dvm.nc",'dvm')      ;
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  art     = load(trim(fnc)//"art.nc",'art')      ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  aru     = load(trim(fnc)//"aru.nc",'aru')      ; !call disp(aru, 'aru = ')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  arv     = load(trim(fnc)//"arv.nc",'arv')      ; !call disp(arv, 'arv = ')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  rfe     = load(trim(fnc)//"rfe.nc",'rfe')      ; 
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  rfw     = load(trim(fnc)//"rfw.nc",'rfw')      ;!call disp(rfw, 'rfw = ') 
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  rfn     = load(trim(fnc)//"rfn.nc",'rfn')      ;!call disp(rfn, 'rfn = ')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  rfs     = load(trim(fnc)//"rfs.nc",'rfs')      ;!call disp(rfs, 'rfs = ')   
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  east_e  = load(trim(fnc)//"east_e.nc",'east_e')   ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  north_e = load(trim(fnc)//"north_e.nc",'north_e')  ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  east_c  = load(trim(fnc)//"east_c.nc",'east_c')   ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  north_c = load(trim(fnc)//"north_c.nc",'north_c')  ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  east_u  = load(trim(fnc)//"east_u.nc",'east_u')   ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  north_u = load(trim(fnc)//"north_u.nc",'north_u')  ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  east_v  = load(trim(fnc)//"east_v.nc",'east_v')   ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  north_v = load(trim(fnc)//"north_v.nc",'north_v')  ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tb      = load(trim(fnc)//"tb.nc",'tb')       ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  sb      = load(trim(fnc)//"sb.nc",'sb')       ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tclim   = load(trim(fnc)//"tclim.nc",'tclim')    ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  sclim   = load(trim(fnc)//"sclim.nc",'sclim')    ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  rot     = load(trim(fnc)//"rot.nc",'rot');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  vfluxf  = load(trim(fnc)//"vfluxf.nc",'vfluxf');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  wusurf  = load(trim(fnc)//"wusurf.nc",'wusurf');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  wvsurf  = load(trim(fnc)//"wvsurf.nc",'wvsurf');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  e_atmos = load(trim(fnc)//"e_atmos.nc",'e_atmos');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  ub      = load(trim(fnc)//"ub.nc",'ub');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  vb      = load(trim(fnc)//"vb.nc",'vb');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  uab     = load(trim(fnc)//"uab.nc",'uab');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  vab     = load(trim(fnc)//"vab.nc",'vab');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  elb     = load(trim(fnc)//"elb.nc",'elb');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  etb     = load(trim(fnc)//"etb.nc",'etb');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  dt      = load(trim(fnc)//"dt.nc",'dt')       ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  uabw    = sub(uab,2,':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  uabe    = sub(uab,imm1,':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  vabs    = sub(vab,':',2)
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  vabn    = sub(vab,':',jmm1)
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  els     = load(trim(fnc)//"els.nc",'els')      ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  eln     = load(trim(fnc)//"eln.nc",'eln')      ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  ele     = load(trim(fnc)//"ele.nc",'ele')      ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  elw     = load(trim(fnc)//"elw.nc",'elw')      ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  ssurf   = load(trim(fnc)//"ssurf.nc",'ssurf')    ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tsurf   = load(trim(fnc)//"tsurf.nc",'tsurf')    ;
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tbe     = sub(tb,im,':',':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  sbe     = sub(sb,im,':',':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  sbw     = sub(sb,1,':',':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tbw     = sub(tb,1,':',':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tbn     = sub(tb,':',jm,':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tbs     = sub(tb,':',1,':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  sbn     = sub(sb,':',jm,':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  sbs     = sub(sb,':',1,':')
!   if(get_rank() == 0)  print*, __FILE__,__LINE__

!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  wtsurf = load(trim(fnc)//"wtsurf.nc",'wtsurf');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  swrad  = load(trim(fnc)//"swrad.nc",'swrad');
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
  tmp_eleeln = mat_zeros_im_jm_1
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  call set(sub(tmp_eleeln,imm1,':',':'), ele)
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  ele = sub(tmp_eleeln,imm1,':',':')
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  tmp_eleeln = mat_zeros_im_jm_1
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  call set(sub(tmp_eleeln,':',jmm1,':'), eln)
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
  eln = sub(tmp_eleeln,':',jmm1,':')
 call MPI_BARRIER (MPI_COMM_WORLD,  ierr); 
!  if (get_rank() == 0) print *,__FILE__,__LINE__
!   if(get_rank() == 0)  print*, __FILE__,__LINE__
!   print *,__FILE__,__LINE__
  call dens(rho, tb, sb)
!   print *,__FILE__,__LINE__
  if(fclim_flag) then
     call dens(rmean, sclim, tclim)
  else
     call set(sub(rmean, ':',':',[1,kbm1]), &
          sub(rho,':',':',[1,kbm1]))
  end if

  !print *,__FILE__,__LINE__
end subroutine
