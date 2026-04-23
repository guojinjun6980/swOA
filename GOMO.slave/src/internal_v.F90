#include "common.h"
subroutine internal_v()
  use openarray
  use config
  use variables
  implicit none
  type(array) dh, tmpa, tmp
  integer :: ierr 
  integer :: local_ind(3) ,i,j,k
  real(kind=8),pointer ::pgg(:,:,:),pa(:,:,:),pc(:,:,:),pee(:,:,:),pvf(:,:,:)

  dh=AYB(dhf)
  tmp = AYB(w) * AZB(v)
  call set(sub(tmp, ':',':',kb), 0.d0)

  vf =(AYB(dhb)*vb-dti2*(advy+ &
       drhoy+AYB(cor*dt*AXF(u))+     &
       grav * AYB(dt)*(DYB(egf+egb)+ &
       DYB(e_atmos)*2.d0)/2.d0 &
       -DZF(tmp)))/dh

  call set(sub(dh,1,':',':'),1.d0)
  call set(sub(dh,':',1,':'),1.d0)

  c=AYB(km)
  tmpa=mat_zeros
  call set(sub(tmpa,':',':',[1,kbm2]),-dti2*( sub(c,':',':',[2,kbm1])+ umol))
  a=tmpa/(dz*dzz*dh*dh) 
  call set(A(kbm1), 0.d0)
  call set(A(kb), 0.d0)

  c=-dti2*(c+umol)/(dz*tmpdzz*dh*dh) 
  call set(C(1), 0.d0)
  call set(C(kb), 0.d0)

  call set( EE(1), A(1)/( A(1)-1.d0 ) )
  call set( GG(1), (dti2*wvsurf/( dz1(1)*dh)-VF(1))/(A(1)-1.d0)  )

  do k=2,kbm2
!    call set(GG(k), 1.d0 / (A(k) + C(k) * (1.d0 - EE(k-1)) -1.d0))
!    call set(EE(k), A(k) * GG(k))
!    call set(GG(k), ( C(k) * GG(k-1) - VF(k) ) * GG(k)) 
  enddo
  call get_local_buffer(pgg,gg)
  call get_local_buffer(pa,a)
  call get_local_buffer(pc,c)
  call get_local_buffer(pee,ee)
  call get_local_buffer(pvf,vf)
  local_ind=shape(pvf)
  do k=3,local_ind(3)-3
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pgg(i,j,k)=1.d0/(pa(i,j,k)+pc(i,j,k)*(1.d0-pee(i,j,k-1))-1.d0)
        pee(i,j,k)=pa(i,j,k)*pgg(i,j,k)
        pgg(i,j,k)=(pc(i,j,k)*pgg(i,j,k-1)-pvf(i,j,k))*pgg(i,j,k)
      end do
    end do
  end do


  tps=AYB(cbc) * sqrt( AYB( AXF( UB(kbm1) ) )*AYB( AXF( UB(kbm1) ) ) + VB(kbm1)*VB(kbm1) )

  call set(VF(kbm1) , ( C(kbm1)* GG(kbm2)-VF(kbm1) )/ &
       (tps*dti2 /(-dz1(kbm1)*dh)-1.d0-C(kbm1)*( EE(kbm2)-1.d0 ) ) ) 
 
  do k=kbm2,1,-1
!    call set(VF(k) , EE(k)*VF(k+1)+GG(k) )
  enddo
  do k=local_ind(3)-3,2,-1
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pvf(i,j,k)=pee(i,j,k)*pvf(i,j,k+1)+pgg(i,j,k)
      end do
    end do
  end do

  vf=vf*dvm
  wvbot=-tps * VF(kbm1)

  call bcond3_v()
  
end subroutine
