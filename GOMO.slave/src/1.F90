subroutine bcond4(ff,f,fb,fbe,fbw,fbn,fbs)
  use openarray
  use config
  use variables
  implicit none
  type(array), intent(inout):: ff
  type(array) :: fff
  type(array), intent(in):: f,fb,fbe,fbw,fbn,fbs
  type(array) :: tmptb,tmpu,tmpv,tmp1,tmp2
  integer :: ierr,sl(6),local_ind(3) ,i,j,k
  real(kind=8),pointer ::
p(:,:,:),pff(:,:,:),pu(:,:,:),pdx(:,:,:),pf(:,:,:),ptmptb(:,:,:),pw(:,:,:),pdzz(:,:,:),pdt(:,:,:),pfff(:,:,:),pv(:,:,:),pdy(:,:,:)
  real(kind=8) :: u1,wm
call tic("bcond4")
  tmptb = mat_zeros
  call set(sub(tmptb,  im,':',':'), fbe)
  call set(sub(tmptb,  1 ,':',':'), fbw)
  call set(sub(tmptb,  ':',jm,':'), fbn)
  call set(sub(tmptb,  ':',1 ,':'), fbs)

!  tmpu=u; tmpv=v
!  call set(sub(tmpu,  imm1,':',':'), sub(tmpu,  im,':',':'))
!  call set(sub(tmpu,  1   ,':',':'), sub(tmpu,  2 ,':',':'))
!  call set(sub(tmpv,  ':',jmm1,':'), sub(tmpv,  ':',jm,':'))
!  call set(sub(tmpv,  ':',1   ,':'), sub(tmpv,  ':',2 ,':'))

! east
  !tmp1 = f-dti*((0.5d0*(u-abs(u)))* &
  !      (tmptb - f)/AXB(dx) + &
  !      (0.5d0*(u + abs(u)))* DXB(f))

  !call set(sub(ff, im,':',[1,kbm1]), &
  !      sub(tmp1, im,':',[1,kbm1]))

  !call set(sub(tmp1,imm1,':',':'), &
  !      sub(tmp1,  im,':',':'))

  !tmp2 = tmp1+0.5d0*dti*(tmpu + abs(tmpu))/tmpu *
  !AZF(w)/dt*DZF(AZB(f))*dz/AZB(dzz)
  !call set(tmp2, 0.0, tmpu .eq. 0.0)

  !call set(sub(ff,im,':',[2,kbm2]), &
  !      sub(tmp2,  imm1,':',[2,kbm2]))
!fff=ff
  call get_local_buffer(p, ff, sl)
  call get_local_buffer(pff,ff)
  call get_local_buffer(pu,u)
  call get_local_buffer(pv,v)
  call get_local_buffer(pdx,dx)
  call get_local_buffer(pdy,dy)
  call get_local_buffer(pf,f)
  call get_local_buffer(ptmptb,tmptb)
  call get_local_buffer(pw,w)
  call get_local_buffer(pdzz,dzz3d)
  call get_local_buffer(pdt,dt)
  local_ind=shape(pff)

call update_ghost(f)
call update_ghost(dx)
call update_ghost(dy)
call update_ghost(w)
         if(sl(2) .eq. im) then
            do k=2,local_ind(3)-1
               i=local_ind(1)-1
               do j=2,local_ind(2)-1
                 u1=2.d0*pu(i,j,k)*dti/(pdx(i,j,2)+pdx(i-1,j,2))
                 if(u1.le.0.d0) then
                   pff(i,j,k)=pf(i,j,k)-u1*(ptmptb(i,j,k)-pf(i,j,k))
                   if(k .ne. 2 .and. k .ne. local_ind(3)-2 .and.
pu(i,j,k) .eq. 0.d0 ) pff(i,j,k)=0.d0
                   !if(pfff(i,j,k) .ne. pff(i,j,k)) print
                   !*,"err1",pfff(i,j,k) , pff(i,j,k),pu(i,j,k),k
                   !if(pfff(i,j,k) .eq. pff(i,j,k)) print *,"right"
                 else
                   pff(i,j,k)=pf(i,j,k)-u1*(pf(i,j,k)-pf(i-1,j,k))
                   !if(pfff(i,j,k) .ne. pff(i,j,k).and. (k.eq.1 .or.
                   !k.eq.local_ind(3)-2)) print *,"err2",pfff(i,j,k) ,
                   !pff(i,j,k),pu(i-1,j,k)
                   !if(pfff(i,j,k) .eq. pff(i,j,k).and. (k.eq.1 .or.
                   !k.eq.local_ind(3)-2)) print *,"right"
                   if(k.ne.2.and.k.ne.local_ind(3)-2) then
                   wm=.5d0*(pw(i-1,j,k)+pw(i-1,j,k+1))*dti/((pdzz(2,2,k-1)+pdzz(2,2,k))*pdt(i-1,j,2))
                   pff(i,j,k)=pff(i,j,k)-wm*(pf(i-1,j,k-1)-pf(i-1,j,k+1))
                   !if(pfff(i,j,k) .ne. pff(i,j,k)) print
                   !*,"err3",pfff(i,j,k) , pff(i,j,k),pu(i-1,j,k)
                   !if(pfff(i,j,k) .eq. pff(i,j,k)) print *,"right"
                   end if
                 end if
               enddo
            enddo
         endif

! west
  call grid_bind(f,-1)
!  tmp1 = f -dti*((.5d0*(tmpu + abs(tmpu)))* &
!       (f - tmptb)/AXF(dx)+ &
!       (.5d0*(tmpu - abs(tmpu)))* DXF(f)/(AXF(dx)))
!  call grid_bind(f, 3)
!
!  call set(sub(ff,  1  ,':',[1,kbm1]), &
!        sub(tmp1,  1,':',[1,kbm1]))
!
!  call set(sub(tmp1, 2,':',':'), &
!        sub(tmp1, 1,':',':'))
!
!
!  tmp2 =tmp1+0.5d0*dti *(u - abs(u))/u * &
!        AZF(w)/ dt* DZF(AZB(f))*dz/AZB(dzz)
!
!  call set(tmp2, 0.0, u .eq. 0.0)
!
!  call set(sub(ff, 1,':',[2,kbm2]), &
!        sub(tmp2, 2,':',[2,kbm2]))

!fff=ff
!  call get_local_buffer(pfff,fff)
         if(sl(1) .eq. 0) then
            do k=2,local_ind(3)-1
               i=2
               do j=2,local_ind(2)-1
                 u1=2.d0*pu(i+1,j,k)*dti/(pdx(i,j,2)+pdx(i+1,j,2))!pu
i+1?
                 if(u1.ge.0.d0) then
                 pff(i,j,k)=pf(i,j,k)-u1*(pf(i,j,k)-ptmptb(i,j,k))
                 if(k .ne. 2 .and. k .ne. local_ind(3)-2 .and.
pu(i+1,j,k) .eq. 0.d0 ) pff(i,j,k)=0.d0
                 !if(pfff(i,j,k) .ne. pff(i,j,k)) print
                 !*,"err1",pfff(i,j,k) , pff(i,j,k),pu(i,j,k),k,u1
                 !if(pfff(i,j,k) .eq. pff(i,j,k)) print *,"right1"
                 else
                 pff(i,j,k)=pf(i,j,k)-u1*(pf(i+1,j,k)-pf(i,j,k))
                 !if(pfff(i,j,k) .ne. pff(i,j,k).and. (k.eq.1 .or.
                 !k.eq.local_ind(3)-2)) print *,"err2",pfff(i,j,k) ,
                 !pff(i,j,k),pu(i-1,j,k)
                 !if(pfff(i,j,k) .eq. pff(i,j,k).and. (k.eq.1 .or.
                 !k.eq.local_ind(3)-2)) print *,"right2"
                 if(k.ne.2.and.k.ne.local_ind(3)-2) then
                 wm=.5d0*(pw(i+1,j,k)+pw(i+1,j,k+1))*dti/((pdzz(2,2,k)+pdzz(2,2,k-1))*pdt(i+1,j,2))
                 pff(i,j,k)=pff(i,j,k)-wm*(pf(i+1,j,k-1)-pf(i+1,j,k+1))
                 !if(pfff(i,j,k) .ne. pff(i,j,k)) print
                 !*,"err3",pfff(i,j,k) , pff(i,j,k),pu(i-1,j,k)
                 !if(pfff(i,j,k) .eq. pff(i,j,k)) print *,"right3"
                 end if
                 end if
               enddo
            enddo
          endif


! north
!  tmp1 = f - dti*((0.5d0*(v-abs(v)))* &
!        (tmptb - f)/AYB(dy) + &
!        (0.5d0*(v+abs(v)))*DYB(f))
!
!  call set(sub(ff,':', jm,[1,kbm1]), &
!        sub(tmp1,':', jm,[1,kbm1]))
!
!  call set(sub(tmp1,':', jmm1 ,':'), &
!        sub(tmp1,':', jm,':'))
!
!
!  tmp2 = tmp1 + 0.5d0*dti*(tmpv + abs(tmpv))/tmpv * &
!        AZF(w)/dt *DZF(AZB(f))*dz/AZB(dzz)
!
!  call set(sub(ff,':',jm,[2,kbm2] ), &
!        sub(tmp2,  ':',jmm1,[2,kbm2]))
!
!  call set(tmp2, 0.0, tmpv .eq. 0.0)

         if(sl(4) .eq. jm) then
            do k=2,local_ind(3)-1
               j = local_ind(2)-1
!dir$ simd
               do i=2,local_ind(1)-1
                 u1=2.d0*pv(i,j,k)*dti/(pdy(i,j,2)+pdy(i,j-1,2))
                 if(u1.le.0.d0) then
                 pff(i,j,k)=pf(i,j,k)-u1*(ptmptb(i,j,k)-pf(i,j,k))
                 if(k .ne. 2 .and. k .ne. local_ind(3)-2 .and. pv(i,j,k)
.eq. 0.d0 ) pff(i,j,k)=0.d0
                 else
                 pff(i,j,k)=pf(i,j,k)-u1*(pf(i,j,k)-pf(i,j-1,k))
                 if(k.ne.2.and.k.ne.local_ind(3)-2) then
                 wm=.5d0*(pw(i,j-1,k)+pw(i,j-1,k+1))*dti/((pdzz(2,2,k-1)+pdzz(2,2,k))*pdt(i,j-1,2))
                 pff(i,j,k)=pff(i,j,k)-wm*(pf(i,j-1,k-1)-pf(i,j-1,k+1))
                 end if
                 end if !endif u1
               enddo
            enddo
          endif



! south
!  tmp1 = f-dti*((0.5d0*(tmpv + abs(tmpv))) * &
!        (f - tmptb)/AYF(dy)+ &
!        (0.5d0 * (tmpv - abs(tmpv)))*DYF(f))
!
!  call set(sub(ff,':', 1,[1,kbm1]), &
!       sub(tmp1,':', 1,[1,kbm1]))
!
!  call set(sub(tmp1,':', 2 ,':'), &
!       sub(tmp1,':', 1 ,':'))
!
!  tmp2 = tmp1+0.5d0*dti*(v - abs(v))/v * &
!       AZF(w) / dt* DZF(AZB(f))*dz/AZB(dzz)
!
!  call set(sub(ff, ':',1,[2,kbm2] ), &
!       sub(tmp2, ':',2,[2,kbm2]))
!
!  call set(tmp2, 0.0, dt_3d .eq. 0.0)
!  call set(tmp2, 0.0, v .eq. 0.0)
!
!  call set(sub(ff, ':',1,[2,kbm2]), 0.d0)
!  call set(sub(ff, ':',jm,[2,kbm2]), 0.d0)
          if(sl(3) .eq. 0) then
            do k=2,local_ind(3)-1
               j=2
!dir$ simd
               do i=2,local_ind(1)-1
                 u1=2.d0*pv(i,j+1,k)*dti/(pdy(i,j,2)+pdy(i,j+1,2))
                 if(u1.ge.0.d0) then
                 pff(i,j,k)=pf(i,j,k)-u1*(pf(i,j,k)-ptmptb(i,j,k))
                 if(k .ne. 2 .and. k .ne. local_ind(3)-2 .and.
pv(i,j+1,k) .eq. 0.d0 ) pff(i,j,k)=0.d0
                 else
                 pff(i,j,k)=pf(i,j,k)-u1*(pf(i,j+1,k)-pf(i,j,k))
                 if(k.ne.2.and.k.ne.local_ind(3)-2) then
                 wm=.5d0*(pw(i,j+1,k)+pw(i,j+1,k+1))*dti/((pdzz(2,2,k)+pdzz(2,2,k-1))*pdt(i,j+1,2))
                 pff(i,j,k)=pff(i,j,k)-wm*(pf(i,j+1,k-1)-pf(i,j+1,k+1))
                 end if
                 end if !endif u1
               enddo
            enddo
          endif


  ff = ff * fsm
call toc("bcond4")

end subroutine
