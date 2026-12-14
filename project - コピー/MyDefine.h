// ----------------------------------------------------------------
//   Definitions of 1D MHD Acceleration in Linear Faraday Type
//                    by Takashi Kikuchi @ NUT
//                                2012.5.11
// ----------------------------------------------------------------
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#ifndef Imax
#define	Imax	1000   // Number of Grids in Space（-DImax=2000 のようにコンパイル時に変えられる）
#endif
#define	Nmax	360000000000LL   // Maximum Time Iteration Number (long long: int では収まらない)

#define ECharge 1.6022e-19  /* --- Electron Charge [C] --- */
#define EMass   9.1095e-31    /* --- Electron Mass [kg] --- */
#define clight  2.9979e8        /* --- Speed of Light in Vacuum [m/sec] --- */
#define AMU     1.6605e-27     /* --- Atomic Mass Unit [kg] --- */
#define EPS0    8.854187817e-12   // Permittivity in Vacuum [F/m]
#define MU0     1.2566370614e-6   // Permeability in Vacuum [H/m]
#define Pi      3.14159   // Circumference Ratio
#define Energy1eV 1.60217733e-12    /* --- Energy [erg] of 1eV --- */
#define ProtonMass      1.6726e-27     /* --- Atomic Mass Unit [kg] --- */
#define kB      1.3807e-23      // Boltzmann Constant [J/K]

#ifndef EndTime
#define EndTime 1000.e-6	// Calculation End Time [sec]（スズ 1000m/s では流路100mmを0.1msで通過するので1msで十分。空気のときは10ms）
#endif

#define	I0	(-1.2e3)	// Peak Current applied by Discharge [kA]
#define	DischargeStart	0.	// Beginning Time of Discharge [sec]
#define	DischargeEnd	500.e-6	// End Time of Discharge [sec]
#define	Inputenergy		27.		// Inputenergy [J]


#define	ChannelLength	100.e-3	// Channel Length [m]
#define	Channelheight	20.e-3	// Channel height [m]
#define	Channelwidth	20.e-3	// Channel width [m]
#define	ElectrodeLength	10.e-3	// Electrode Length [m]

#define	ElectrodeStart	90.e-3//(ChannelLength/2+ElectrodeLength)	// Left of Electrode [m]
#define	ElectrodeEnd	100.e-3//(ChannelLength-ElectrodeLength)	// Right of Electrode [m]

#define B0	0.7// Maximum Value of Applied Magnetic Flux Density [T]

// ----------------------------------------------------------------
//   スズ (Sn) プラズマの条件（ステップ2で追加）
// ----------------------------------------------------------------
#define	EOS_TABLE_FILE	"sn_eos.txt"	// Saha の式で作った状態方程式の表 (tools/saha_tin.py --eos)
#define	GammaFrozen	(5./3.)	// 単原子気体の比熱比（音速の見積もりに使う。電離の効果を除いた値で、音速を大きめに見積もるので安全側）

#define	Tin0	7000.	// 流入温度 [K]（約0.6eV）
#define	Rhoin0	1.0e-5	// 流入密度 [kg/m^3]（7000K で約10Pa）
#define	Uin0	1000.	// 流入速度 [m/s]

// 放電加熱区間（格子251〜750）に current.csv の電流を流すか
//   0: 流さない（スズはレーザープラズマとして、すでに高温で流入するため）
//   1: 流す（空気の計算と同じ。電流値は大気圧の空気用なので、スズでは極端な加熱になる）
#define	USE_DISCHARGE	0

// 流路全体の分布 Results2_2.dat を出力するか（大きなファイルになる）
//   コンパイル時に -DUSE_OUTPUT2=0 で止められる
#ifndef USE_OUTPUT2
#define	USE_OUTPUT2	1
#endif

// Accelerator.c の関数
extern	void	SetAccMagnet( void );

// EOS.c の関数
extern	void	LoadEOSTable( void );
extern	double	EosEnergy( double rho, double T );
extern	void	EosState( double rho, double e, double *T, double *p, double *sig, double *nel );
