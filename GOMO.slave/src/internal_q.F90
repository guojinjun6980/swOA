#include "common.h"
subroutine internal_q()
use mpi
  use openarray
  use config
  use variables
  implicit none
  real*8 a1,b1,a2,b2,c1,e1,e2,sef,cbcnst,surfl,shiw
  type(array) :: utau2,l0,p,cc,boygr,gh, stf
  type(array) :: filter, AZB_kq
  type(array) :: dh, kn, sh, sm, kappa_l0
  integer :: ierr,local_ind(3) ,i,j,k
  real(kind=8),pointer :: pgg(:,:,:),pa(:,:,:),pc(:,:,:),pee(:,:,:),pdtef(:,:,:),pkn(:,:,:),pq2f(:,:,:),pl(:,:,:),pdhf(:,:,:),pq2lf(:,:,:),pfsm(:,:,:),pkh(:,:,:),pkm(:,:,:)

  real(kind=8) :: q2fmax, q2lfmax

  type(node) tmp
  integer :: sl(6)
 call g_flag(0) 
!call tic("internal_q_01")
  dhf = h + etf;
!call toc("internal_q_01")
!call tic("internal_q_02")

  q2f= (q2b*dhb-dti2*(-DZB(AZF(w*q2)) &
       + DXF(AXB(q2) *AXB(dt)* AZB(u) &
       -AZB(AXB(aam))*AXB(h)*DXB(q2b)*dum) &
       +DYF(AYB(q2)* AYB(dt)* AZB(v) &
       -AZB(AYB(aam))*AYB(h)*DYB(q2b)*dvm)))/dhf

!call toc("internal_q_02")
!call tic("internal_q_03")
  q2lf= (q2lb*dhb-dti2*(-DZB(AZF(w*q2l)) &
       +DXF(AXB(q2l)*AXB(dt)* AZB(u) &
       -AZB(AXB(aam))*AXB(h)* DXB(q2lb)*dum ) &
       +DYF(AYB(q2l)*AYB(dt)*AZB(v)  &
       -AZB(AYB(aam))*AYB(h)*DYB(q2lb)*dvm)))/dhf

!call toc("internal_q_03")
!call tic("internal_q_04")
  a1=0.92d0;      b1=16.6d0;  a2=0.74d0;
  b2=10.1d0;      c1=0.08d0
  e1=1.8d0;       e2=1.33d0;  sef=1.d0;
  cbcnst=100.d0;  surfl=2.d5; shiw=0.d0

  ee=mat_zeros; gg=mat_zeros; l0=mat_zeros;

!call toc("internal_q_04")
!call tic("internal_q_05")
  do i = 2, kbm1
    !call set(A(i), dzz1(i-1)*dz1(i))
  end do
  call get_local_buffer(pa,a)
  local_ind=shape(pa)
  !call display(a,"a=")
  do k=3,local_ind(3)-2
    do j=2,local_ind(2)
!dir$ simd
      do i=2,local_ind(1)
        pa(i,j,k)=dzz1(k-1-1)*dz1(k-1)
      end do
    end do
  end do

!call toc("internal_q_05")
!call tic("internal_q_06")
  a=-dti2*(AZF(kq)+umol)/(a*dhf*dhf)
!call toc("internal_q_06")
!call tic("internal_q_07")
  call set(A(1),  0.d0)

!call toc("internal_q_07")
!call tic("internal_q_08")
  call get_local_buffer(pc,c)
  do i = 2, kbm1
     !call set(C(i), dzz1(i-1)*dz1(i-1))
  end do
  do k=3,local_ind(3)-2
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pc(i,j,k)=dzz1(k-1-1)*dz1(k-1-1)
      end do
    end do
  end do

!call toc("internal_q_08")
!call tic("internal_q_09")

  c=-dti2*(AZB(kq)+umol)/(c*dhf*dhf)
  call set(C(kb),0.d0)

!call toc("internal_q_09")
!call tic("internal_q_10")
  utau2 = sqrt(AXF(wusurf)*AXF(wusurf) +AYF(wvsurf)*AYF(wvsurf))
  
!call toc("internal_q_10")
!call tic("internal_q_11")
  call set(GG(1),(15.8d0*cbcnst)**(2.d0/3.d0)*utau2)

!call toc("internal_q_11")
!call tic("internal_q_12")
  l0 = rep(surfl*utau2/grav, 1, 1, kb)

!call toc("internal_q_12")
!call tic("internal_q_13")
  call set(sub(q2f,':',':',kb), &
       sqrt(AXF(wubot)*AXF(wubot) +AYF(wvbot)*AYF(wvbot))*(16.6d0**(2.d0/3.d0))*sef)

!call toc("internal_q_13")
!call tic("internal_q_14")
  p=grav*rhoref*(-zz * mat_ones * h)*1.d-4

!call toc("internal_q_14")
!call tic("internal_q_15")
  cc=1449.10d0+0.00821d0*p+4.55d0*(t+tbias) &
       -0.045d0*(t+tbias)*(t+tbias) +1.34d0*(s+sbias-35.0d0)
  
!call toc("internal_q_15")
!call tic("internal_q_16")
  cc=cc/sqrt((1.d0-0.01642d0*p/cc)*(1.d0-0.4d0*p/(cc*cc)))

!call toc("internal_q_16")
!call tic("internal_q_17")
  call set(sub(cc,':',':',kb), 0.d0)

!call toc("internal_q_17")
!call tic("internal_q_18")
  q2b =abs(q2b);  q2lb=abs(q2lb);

!call toc("internal_q_18")
!call tic("internal_q_19")
  boygr=-grav*DZB(rho)/h + grav*grav/AZB(cc*cc)

!call toc("internal_q_19")
!call tic("internal_q_20")
  l=q2lb / q2b

!call toc("internal_q_20")
!call tic("internal_q_21")
  call grid_bind(l0, 7)
  kappa_l0 = kappa * l0 

!call toc("internal_q_21")
!call tic("internal_q_22")
  call set(l, max(l, kappa_l0), (z_3d > -0.5d0))

!call toc("internal_q_22")
!call tic("internal_q_23")
  gh = l*l * boygr / q2b
  
!call toc("internal_q_23")
!call tic("internal_q_24")
  call set(gh, 0.028d0, gh > 0.028d0)

!call toc("internal_q_24")
!call tic("internal_q_25")
  call set(L(1),  kappa * L0(1))
  call set(L(kb) , 0.d0)
  
!call toc("internal_q_25")
!call tic("internal_q_26")
  call set(sub(gh,':',':',1),  0.d0)
  call set(sub(gh,':',':',kb), 0.d0)      

!call toc("internal_q_26")
!call tic("internal_q_27")
  kn = km*sef*(DZB(AXF(u)) *DZB(AXF(u)) + DZB(AYF(v))*DZB(AYF(v)))/(dhf*dhf)&
       -shiw*km*boygr + kh*boygr
!call toc("internal_q_27")
!call tic("internal_q_28")
  dtef=sqrt(q2b)/(b1*l+small)
  
!call toc("internal_q_28")
!call tic("internal_q_29")
  call set(DTEF(1),  0.d0)
  call set(DTEF(kb), 0.d0)
  
!call toc("internal_q_29")
!call tic("internal_q_30")

  call get_local_buffer(pgg,gg)
  call get_local_buffer(pa,a)
  call get_local_buffer(pc,c)
  call get_local_buffer(pee,ee)
  call get_local_buffer(pdtef,dtef)
  call get_local_buffer(pkn,kn)
  call get_local_buffer(pq2f,q2f)
  local_ind=shape(pq2f)
  do k=3,local_ind(3)-2
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pgg(i,j,k)=1.d0/(pa(i,j,k)+pc(i,j,k)*(1.d0-pee(i,j,k-1))-2.d0*dti2*pdtef(i,j,k)-1.d0)
        pee(i,j,k)=pa(i,j,k)*pgg(i,j,k)
        pgg(i,j,k)=(-2.d0*dti2*pkn(i,j,k)+pc(i,j,k)*pgg(i,j,k-1)-pq2f(i,j,k))*pgg(i,j,k)
      end do
    end do
  end do
  !!call toc('08.09')  
  
!call toc("internal_q_30")
!call tic("internal_q_31")

  !!call tic('08.10')  
  do k=local_ind(3)-2,2,-1
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pq2f(i,j,k)=pee(i,j,k)*pq2f(i,j,k+1)+pgg(i,j,k)
      end do
    end do
  end do
  !!call toc('08.10')  
  
!call toc("internal_q_31")
!call tic("internal_q_32")
  call grid_bind(q2f, 7)

!call toc("internal_q_32")
!call tic("internal_q_33")
  !!-----------------------solve q2lf
  call set(EE(2), 0.d0)
  call set(GG(2), 0.d0)
  call set(Q2LF(kb), 0.d0) 
  call set(Q2LF(1), 0.d0)

!call toc("internal_q_33")
!call tic("internal_q_34")
  call get_local_buffer(pl,l)
  call get_local_buffer(pdhf,dhf)
  do k=3,local_ind(3)-2
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pdtef(i,j,k)=pdtef(i,j,k)*(1.d0+e2*((1.d0/abs(z1(k-1)-z1(1))+1.d0/abs(z1(k-1)-z1(kb)))*pl(i,j,k)/(pdhf(i,j,2)*kappa))**2)
      end do
    end do
  end do

!call toc("internal_q_34")
!call tic("internal_q_35")

  call get_local_buffer(pq2lf,q2lf)
  do k=3,local_ind(3)-2
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pgg(i,j,k)=1.d0/(pa(i,j,k)+pc(i,j,k)*(1.d0-pee(i,j,k-1))-(dti2*pdtef(i,j,k)+1.d0))
        pee(i,j,k)=pa(i,j,k)*pgg(i,j,k)
        pgg(i,j,k)=(dti2*(-pkn(i,j,k)*pl(i,j,k)*e1)+pc(i,j,k)*pgg(i,j,k-1)-pq2lf(i,j,k))*pgg(i,j,k)
      end do
    end do
  end do

!call toc("internal_q_35")
!call tic("internal_q_36")

  do k=local_ind(3)-2,3,-1
    do j=2,local_ind(2)-1
!dir$ simd
      do i=2,local_ind(1)-1
        pq2lf(i,j,k)=pee(i,j,k)*pq2lf(i,j,k+1)+pgg(i,j,k)
      end do
    end do
  end do
  
!call toc("internal_q_36")
!call tic("internal_q_37")
  call grid_bind(q2lf, 7)

!call toc("internal_q_37")
!call tic("internal_q_38")
  filter = (q2f <= small) .or. (q2lf <= small)
  
!call toc("internal_q_38")
!call tic("internal_q_39")
  call set(sub(filter, ':',':',1),  0)
  call set(sub(filter, ':',':',kb), 0)

!call toc("internal_q_39")
!call tic("internal_q_40")
  call set(q2f, small, filter)

!call toc("internal_q_40")
!call tic("internal_q_41")
  dt_3d = rep(dt, 1, 1, kb)
!call toc("internal_q_41")
!call tic("internal_q_42")
  call set(q2lf, 0.1d0 * dt_3d * small, filter)
  
!call toc("internal_q_42")
!call tic("internal_q_43")
  sh=a2*(1.d0-6.d0*a1/b1)/(1.d0-(3.d0*a2*b2+18.d0*a1*a2)*gh)

!call toc("internal_q_43")
!call tic("internal_q_44")
  sm=(a1*(1.d0-3.d0*c1-6.d0*a1/b1) &
       + sh*(18.d0*a1*a1+9.d0*a1*a2)*gh)/(1.d0-(9.d0*a1*a2)*gh)

!call toc("internal_q_44")
!call tic("internal_q_45")
  kn = l * sqrt(abs(q2))
  kq = (kn * 0.41d0 * sh + kq) * 0.5d0
  km = (kn * sm + km) * 0.5d0;
  kh = (kn * sh + kh) * 0.5d0;

!call toc("internal_q_45")
!call tic("internal_q_46")
  call get_local_buffer(pfsm, fsm, sl)
  call get_local_buffer(pkh, kh)
  call get_local_buffer(pkm, km)

!north
!  call set(sub(km,':',jm,':'), &
!       sub(km,':',jmm1,':')*sub(fsm,':',jm,':')) 
!  call set(sub(kh,':',jm,':'), &
!       sub(kh,':',jmm1,':')*sub(fsm,':',jm,':'))     
  if(sl(4) .eq. jm) then
     do k=2,local_ind(3)-1
        j = local_ind(2)-1
        do i=2,local_ind(1)-1
          pkm(i,j,k)=pkm(i,j-1,k)*pfsm(i,j,2)
          pkh(i,j,k)=pkh(i,j-1,k)*pfsm(i,j,2)
        enddo
     enddo
   endif


!south
!  call set(sub(km,':',1,':'),  &
!       sub(km,':', 2  ,':')*sub(fsm,':',1,':')) 
!  call set(sub(kh,':',1,':'),  &
!       sub(kh,':', 2  ,':')*sub(fsm,':',1,':'))  
  if(sl(3) .eq. 0) then
     do k=2,local_ind(3)-1
        j=2
        do i=2,local_ind(1)-1
          pkm(i,j,k)=pkm(i,j+1,k)*pfsm(i,j,2)
          pkh(i,j,k)=pkh(i,j+1,k)*pfsm(i,j,2)
        enddo
     enddo
   endif



!call toc("internal_q_46")
!call tic("internal_q_47")
!east
!  call set(sub(km, im,':',':'), &
!       sub(km,imm1,':',':')*sub(fsm, im,':',':')) 
!  call set(sub(kh, im,':',':'), &
!       sub(kh,imm1,':',':')*sub(fsm, im,':',':'))    

   if(sl(2) .eq. im) then
     do k=2,local_ind(3)-1
        i=local_ind(1)-1
        do j=2,local_ind(2)-1
          pkm(i,j,k)=pkm(i-1,j,k)*pfsm(i,j,2)
          pkh(i,j,k)=pkh(i-1,j,k)*pfsm(i,j,2)
        enddo
     enddo
   endif


!west
!  call set(sub(km, 1, ':',':'), &
!       sub(km,  2, ':',':')*sub(fsm,  1,':',':')) 
!  call set(sub(kh, 1, ':',':'), &
!       sub(kh,  2, ':',':')*sub(fsm,  1,':',':')) 

   if(sl(1) .eq. 0) then
     do k=2,local_ind(3)-1
        i=2
        do j=2,local_ind(2)-1
          pkm(i,j,k)=pkm(i+1,j,k)*pfsm(i,j,2)
          pkh(i,j,k)=pkh(i+1,j,k)*pfsm(i,j,2)
        enddo
     enddo
   endif

!call toc("internal_q_47")
!call tic("internal_q_48")
 call g_flag(0) 
  call bcond6()
!call toc("internal_q_48")
!call tic("internal_q_49")
  call smoth_update()

!call toc("internal_q_49")
end subroutine
