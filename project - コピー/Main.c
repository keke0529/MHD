// ----------------------------------------------------------------
//   Main Function of 1D MHD Acceleration in Linear Faraday Type
//                    by Takashi Kikuchi @ NUT
//                                2012.5.11
//                                modified 2012.5.14 (add Bind)
// ----------------------------------------------------------------
#include "MyDefine.h"
#include "Variable.h"

extern	void 	GetMemory( void );
extern	void	InitialCondition( void );
extern	void 	BoundaryCondition( void );
extern	void	Output( void );
extern	void	Output2( void );
extern	void	ContinuousEq( void );
extern	void	NSEq( void );
extern	void	EnergyEq( void );
extern	void	EOS( void );
extern	void	dtControl( void );
extern	void	CurrentDensity( void );
extern	void	VoltageDensity( void );
extern	void	InducedMagneticFlux( void );
extern	void	Shift( void );
extern	void	FreeMemory( void );
extern	void	ReadAccParams( void );
extern	void	AcceleratorCurrent( void );
extern	void	OutputAcc( void );
extern	void	OutputAccProfile( void );
extern	void	OutputSnapshot( void );
//extern  void    Loss(void);
 

int main( int argc, char *argv[] )
{
	long long	n=0;   // Nmax が int に収まらないので long long
	double	NextOutputTime= 0.;
	GetMemory();   // Memory Allocation
	ReadAccParams();   // 加速機の条件を acc_params.txt から読む

	Time= 0.0;

	InitialCondition();   // Initial Condition Set
	Output();   // Output of Initial Condition to File
	if( USE_OUTPUT2 ) Output2();   // Output of Initial Condition to File
	CurrentDensity();   // Applied Current Density
	AcceleratorCurrent();   // 加速機の電流
	VoltageDensity();



	// --- Calculation Iteration Start ---
	for( n=0; n<=Nmax; n++ ){
		Time += dt;
		ContinuousEq();   // Continuous Equation Solver
		EOS();   // Equation-Of-State

		
		CurrentDensity();   // Applied Current Density
		AcceleratorCurrent();   // 加速機の電流（ホール効果を含む）
		//InducedMagneticFlux();   // Magnetic Flux Density Induced by Discharge Current
		
//		Loss();
		NSEq();   // Momentum Equation Solver
		EnergyEq();   // Energy Equation Solver
		VoltageDensity();
		BoundaryCondition();   // Boundary Condition
		dtControl();   // Time Step Width Controller
		Shift();   // Shift New->Old Values

		
		// --- Output Calculation Result ---
		if( Time >= NextOutputTime ){
			printf( "%lld\t%e\t%e\t%e\t%e\t%e\t%e\n", n, Time, dt, uold[Imax], Vi[Imax], Temp[Imax], sqrt( Gamma*Pressure[Imax]/rhonew[Imax] ));
			Output();
			if( USE_OUTPUT2 ) Output2();
			OutputAcc();
			NextOutputTime += OutputStep;
		}

		OutputSnapshot();   // 速度分布のスナップショット（SnapStep ごと）

		if( Time > EndTime ) break;   // Calculation End ?
	}

	Output();
	if( USE_OUTPUT2 ) Output2(); // --- Output Calculation Result ---
	OutputAccProfile();   // 最後の分布

	FreeMemory();

	return	0;
}
