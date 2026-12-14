// ---------------------------------
//   Initial Conditions
//       by Takashi Kikuchi @ NUT
//            2012.5.11
//    modified 2012.5.14 (add Bind)
// ---------------------------------
#include "MyDefine.h"

extern	void 	EOS( void );
//extern  void    Loss(void );

extern	double	u0, Tg0, rho0, J0;
extern	double	*Eold, *Enew, *Estar;
extern	double	*rhoold, *rhonew, *rhostar;
extern	double	*uold, *unew, *ustar;
extern	double	*Cv, *Bext, *Bind, *jy, *jin, *sigma, *R, *I, *Vi;
extern	double	dz, dt, dttotal, J, Je, V, P1, P11, P1e, P2, P2e;
extern	double	Gamma;
extern	double	OutputStep;


void InitialCondition( void )
{
	int	i;
	double	zz;


	dt= 1.e-15;   // Initial Time Step Width [sec]
	dz= ChannelLength / (double)(Imax-2);   // Spatial Step Width [m]
	J=0;
	Je=0;
	V=0;
	P1=0;
	P11=0;
	P1e=0;
	P2=0;
	P2e=0;
	dttotal=0;

	LoadEOSTable();   // スズの状態方程式の表を読み込む

	Tg0= Tin0;   // Initial Temperature [K]（スズ: MyDefine.h で設定）
	rho0= Rhoin0; // Initail Mass Density [kg/m^3]
	u0= Uin0;   // Initial Velocity [m/s]
	J0= I0 / (ElectrodeLength * 20.e-3);   // Maximum Current Density [A/m^2]
	Gamma= GammaFrozen;   // Specific Heat Ratio（単原子気体 5/3。音速の見積もり用）
	
	
	// --- Set Initial Condition (Velocity & Magnetic Flux Density) ---
	for( i=0; i<=Imax; i++ ){
		zz= (double)(i-1) * dz;
		
		uold[i]= u0;	// Initial Velocity [m/s]
		unew[i]= u0;	// Initial Velocity [m/s]
		ustar[i]= u0;	// Initial Velocity [m/s]
		
		// Magnetic Flux Density [T] applied by External Magnets
		//Bext[i]= B0 * exp( - pow( zz-ChannelLength/2., 2. ) / pow( ChannelLength, 3. ) );
		// （ステップ3）磁場は加速区間だけにかける。下の SetAccMagnet() で設定する
		// Magnetic Flux Density [T] induced by Discharge Current
		Bind[i]= 0.;
	}
	

	SetAccMagnet();   // 加速区間に磁場をかける（Accelerator.c）

	// --- Set Initial Condition ---
	for( i=0; i<=Imax; i++ ){
		Cv[i]= 1.5*kB/(118.71*AMU); // Heat Capacity [J/kg K]（電離を除いたスズの値。今は計算に使っていない）
		rhonew[i]= rhostar[i]= rhoold[i]= rho0;	// Density [kg/m^3]
		// Total Energy of Unit Volume [J/m^3]（内部エネルギーは電離分を含めて表から求める）
		Enew[i]= Estar[i]= Eold[i]= rho0*( EosEnergy( rho0, Tg0 ) + 0.5*u0*u0 );
		jy[i]= 0.0;   // Current Density [A/m^2]
		jin[i]=0.;
	}

	
	// --- Equation-Of-State Calculation ---
	EOS();

	// --- Set Initial Condition ---
	/*for( i=0; i<=Imax; i++ ){
		R[i]=1.;
		//R[i]=Channelheight/(sigma[i]*(Channelwidth*0.0001));
		I[i]=0.;
		Vi[i]=0.;
		if( 900 <= i && i <= 999 ){
			Vi[i]=uold[i]*Bext[i]*Channelheight;
		}
	}*/

	// Loss calculation
//	Loss();

	OutputStep= 1.e-6;   // Output Time Step of Calculation Result to File
}
