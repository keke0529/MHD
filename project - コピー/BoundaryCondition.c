// ---------------------------------
//   Boundary Condition
//       by Takashi Kikuchi @ NUT
//            2012.5.11
// ---------------------------------
#include "MyDefine.h"

extern	double	dt, dz;
extern	double	u0, Tg0, rho0;//条件
extern	double	*rhonew, *Enew, *unew;
extern	double	*rhostar, *Estar, *ustar;
extern	double	*rhoold, *Eold, *uold;
extern	double	*Cv; //定積定数


void BoundaryCondition( void )
{
	// --- Inlet Boundary Condition 入口境界条件---
	rhonew[0]= rhostar[0]= rhoold[0]= rho0;
	Enew[0]= Estar[0]= Eold[0]= rho0*( EosEnergy( rho0, Tg0 ) + 0.5*u0*u0 );
	unew[0]= ustar[0]= uold[0]= u0;
	unew[1]= ustar[1]= uold[1]= u0;

	// --- Outlet Boundary Condition 出口境界条件---
	rhonew[Imax-1]= rhoold[Imax-1] - dt/dz*uold[Imax-1]*(rhoold[Imax-1]-rhoold[Imax-2]);
	Enew[Imax-1]= Eold[Imax-1] - dt/dz*uold[Imax-1]*(Eold[Imax-1]-Eold[Imax-2]);
	unew[Imax-1]= uold[Imax-1] - dt/dz*uold[Imax-1]*(uold[Imax-1]-uold[Imax-2]);
	unew[Imax]= uold[Imax] - dt/dz*uold[Imax]*(uold[Imax]-uold[Imax-1]);
}
