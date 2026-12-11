// ---------------------------------
//   Continuous Equation Solver
//       by Takashi Kikuchi @ NUT
//            2012.5.11
//			modified 2013.8.29 (2nd-Order Upwind)
//			modified 2013.8.30 (3rd-Order Upwind & MmB)
// ---------------------------------
#include "MyDefine.h"

extern	double	*rhonew, *rhostar;
extern	double	*rhoold, *uold;
extern	double	dt, dz;


void ContinuousEq( void )
{
	int	i, iup;
	double	U;//速度
	double	ffmin, ffmax;


	i=1;
	U= 0.5*(uold[i]+uold[i+1]);
	
	// --- Advection Term ---
	if( U < 0. ){
		rhostar[i]= rhoold[i] - dt/dz*U*(rhoold[i+1]-rhoold[i]);
	}
	else{
		rhostar[i]= rhoold[i] - dt/dz*U*(rhoold[i]-rhoold[i-1]);
	}
	
	
	// --- Non-Advection Term ---
	rhonew[i]= rhostar[i] - dt/dz*rhoold[i]*(uold[i+1]-uold[i]);

	
	for( i=2; i<=Imax-3; i++ ){

		U= 0.5*(uold[i]+uold[i+1]);

		// --- Advection Term ---
		if( U < 0. ){
//			rhostar[i]= rhoold[i] - dt/dz*U*(rhoold[i+1]-rhoold[i]);	// 1st-Order Upwind
//			rhostar[i]= rhoold[i] - U*dt*( - rhoold[i+2] + 4.*rhoold[i+1] - 3.*rhoold[i] ) / (2.*dz);	// 2nd-Order Upwind
			rhostar[i]= rhoold[i] - U*dt*( - rhoold[i+2] + 6.*rhoold[i+1] - 3.*rhoold[i] - 2.*rhoold[i-1] ) / (6.*dz);	// 3rd-Order Upwind
		}
		else{
//			rhostar[i]= rhoold[i] - dt/dz*U*(rhoold[i]-rhoold[i-1]);	// 1st-Order Upwind
//			rhostar[i]= rhoold[i] - U*dt*( 3.*rhoold[i] - 4.*rhoold[i-1] + rhoold[i-2] ) / (2.*dz);	// 2nd-Order Upwind
			rhostar[i]= rhoold[i] - U*dt*( 2.*rhoold[i+1] + 3.*rhoold[i] - 6.*rhoold[i-1] + rhoold[i-2] ) / (6.*dz);	// 3rd-Order Upwind
		}


		// --- MmB (Maximum and Minimum Bound) Scheme ---
		iup= i-1;
		if( U < 0. ){
			iup= i+1;
		}
		
		ffmax= rhoold[i];
		if( ffmax < rhoold[iup] ) ffmax= rhoold[iup];
		if( rhostar[i] > ffmax ) rhostar[i]= ffmax;
		
		ffmin= rhoold[i];
		if( ffmin > rhoold[iup] ) ffmin= rhoold[iup];
		if( rhostar[i] < ffmin ) rhostar[i]= ffmin;
		
		
		// --- Non-Advection Term ---
		rhonew[i]= rhostar[i] - dt/dz*rhoold[i]*(uold[i+1]-uold[i]);
	}
	
	
	i=Imax-2;
	U= 0.5*(uold[i]+uold[i+1]);
	
	// --- Advection Term ---
	if( U < 0. ){
		rhostar[i]= rhoold[i] - dt/dz*U*(rhoold[i+1]-rhoold[i]);
	}
	else{
		rhostar[i]= rhoold[i] - dt/dz*U*(rhoold[i]-rhoold[i-1]);
	}
	
	
	// --- Non-Advection Term ---
	rhonew[i]= rhostar[i] - dt/dz*rhoold[i]*(uold[i+1]-uold[i]);

}
