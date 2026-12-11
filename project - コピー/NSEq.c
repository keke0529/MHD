// ---------------------------------
//   Momemtum Equation Solver
//       by Takashi Kikuchi @ NUT
//            2012.5.11
//   modified 2012.5.14 (add Bind)
//   modified 2013.8.29 (2nd-Order Upwind)
//	modified 2013.8.30 (3rd-Order Upwind & MmB)
// ---------------------------------
#include "MyDefine.h"

extern	double	*unew, *ustar, *uold;
extern	double	*rhoold;
extern	double	*Pressure;
extern	double	*jy, *Bext, *Bind;
extern	double	dt, dz;
extern double *Pl;


void NSEq( void )
{
	int	i, iup;
	double	Rho, Jy, Bx,pl;
	double	ffmin, ffmax;


	i=2;
	// --- Advection Term ---
	if( uold[i] < 0. ){
		ustar[i]= uold[i] - dt/dz*uold[i]*(uold[i+1]-uold[i]);
	}
	else{
		ustar[i]= uold[i] - dt/dz*uold[i]*(uold[i]-uold[i-1]);
	}
	
	Rho= 0.5*(rhoold[i]+rhoold[i-1]);
	Jy= 0.5*(jy[i]+jy[i-1]);
	pl = 0.5*(Pl[i]+Pl[i-1]);
	Bx= Bext[i] + Bind[i];
	
	
	// --- Non-Advection Term ---
	unew[i]= ustar[i] - dt/dz/Rho*(Pressure[i]-Pressure[i-1]) - dt/Rho*Jy*Bx - dt*pl/Rho*0   ;
	
	
	for( i=3; i<=Imax-3; i++ ){

		// --- Advection Term ---
		if( uold[i] < 0. ){
//			ustar[i]= uold[i] - dt/dz*uold[i]*(uold[i+1]-uold[i]);	// 1st-Order Upwind
//			ustar[i]= uold[i] - uold[i]*dt*( - uold[i+2] + 4.*uold[i+1] - 3.*uold[i] ) / (2.*dz);	// 2nd-Order Upwind
			ustar[i]= uold[i] - uold[i]*dt*( - uold[i+2] + 6.*uold[i+1] - 3.*uold[i] - 2.*uold[i-1] ) / (6.*dz);	// 3rd-Order Upwind
		}
		else{
//			ustar[i]= uold[i] - dt/dz*uold[i]*(uold[i]-uold[i-1]);	// 1st-Order Upwind
//			ustar[i]= uold[i] - uold[i]*dt*( 3.*uold[i] - 4.*uold[i-1] + uold[i-2] ) / (2.*dz);	// 2nd-Order Upwind
			ustar[i]= uold[i] - uold[i]*dt*( 2.*uold[i+1] + 3.*uold[i] - 6.*uold[i-1] + uold[i-2] ) / (6.*dz);	// 3rd-Order Upwind
		}

	// --- MmB (Maximum and Minimum Bound) Scheme ---
		iup= i-1;
		if( uold[i] < 0. ){
			iup= i+1;
		}
		
		ffmax= uold[i];
		if( ffmax < uold[iup] ) ffmax= uold[iup];
		if( ustar[i] > ffmax ) ustar[i]= ffmax;
		
		ffmin= uold[i];
		if( ffmin > uold[iup] ) ffmin= uold[iup];
		if( ustar[i] < ffmin ) ustar[i]= ffmin;

		
		Rho= 0.5*(rhoold[i]+rhoold[i-1]);
		Jy= 0.5*(jy[i]+jy[i-1]);
		pl = 0.5*(Pl[i]+Pl[i-1]);
		Bx= Bext[i] + Bind[i];
		
		
		// --- Non-Advection Term ---
		unew[i]= ustar[i] - dt/dz/Rho*(Pressure[i]-Pressure[i-1]) - dt/Rho*Jy*Bx - dt*pl/Rho*0;
	}
	
	
	i=Imax-2;
	// --- Advection Term ---
	if( uold[i] < 0. ){
		ustar[i]= uold[i] - dt/dz*uold[i]*(uold[i+1]-uold[i]);
	}
	else{
		ustar[i]= uold[i] - dt/dz*uold[i]*(uold[i]-uold[i-1]);
	}
	
	Rho= 0.5*(rhoold[i]+rhoold[i-1]);
	Jy= 0.5*(jy[i]+jy[i-1]);
	pl = 0.5*(Pl[i]+Pl[i-1]);
	Bx= Bext[i] + Bind[i];
	
	
	// --- Non-Advection Term ---
	unew[i]= ustar[i] - dt/dz/Rho*(Pressure[i]-Pressure[i-1]) - dt/Rho*Jy*Bx - dt*pl/Rho*0   ;
	
}
