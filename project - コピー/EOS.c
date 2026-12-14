// ---------------------------------
//   Equation-Of-State
//       by Takashi Kikuchi @ NUT
//            2012.5.11 modified on 2014.3.17 (Sigma Fitting)
//
//   スズ (Sn) プラズマ用に書き換え
//     ・Saha の式で作った表 sn_eos.txt を使う（tools/saha_tin.py で作成）
//     ・電離に使われるエネルギーを含めて、内部エネルギーから温度を求める
//     ・圧力は p = (1 + Z) n kT（Z: 平均電離度）
//     ・導電率も同じ表から読む（Spitzer + 電子-中性原子衝突）
// ---------------------------------
#include "MyDefine.h"
#include <stdlib.h>

extern	double	*Pressure, *uold;
extern	double	*rhostar, *Estar;
extern	double	*sigma, *ne;
extern  double  *Temp;

// --- 表のデータ ---
static int    NR, NT;             // 密度の点数, 温度の点数
static double LR0, DLR, T0, DT;   // log10(密度) の最小値と刻み, 温度の最小値と刻み
static double *Etab, *Ptab, *Stab, *Ntab;   // 比内部エネルギー [J/kg], 圧力 [Pa], 導電率 [S/m], 電子密度 [m^-3]

#define IDX(ir,it)	((ir)*NT + (it))


// 表を読み込む（最初に1回だけ呼ぶ）
void LoadEOSTable( void )
{
	FILE *fp;
	int n, N;

	fp= fopen( EOS_TABLE_FILE, "r" );
	if( fp == NULL ){
		fprintf( stderr, "%s を開けません。tools/saha_tin.py --eos で作成してください。\n", EOS_TABLE_FILE );
		exit( EXIT_FAILURE );
	}
	if( fscanf( fp, "%d %d %lf %lf %lf %lf", &NR, &NT, &LR0, &DLR, &T0, &DT ) != 6 ){
		fprintf( stderr, "%s の1行目が読めません。\n", EOS_TABLE_FILE );
		exit( EXIT_FAILURE );
	}
	N= NR*NT;
	Etab= (double*)malloc( N*sizeof(double) );
	Ptab= (double*)malloc( N*sizeof(double) );
	Stab= (double*)malloc( N*sizeof(double) );
	Ntab= (double*)malloc( N*sizeof(double) );
	for( n=0; n<N; n++ ){
		if( fscanf( fp, "%lf %lf %lf %lf", &Etab[n], &Ptab[n], &Stab[n], &Ntab[n] ) != 4 ){
			fprintf( stderr, "%s の読み込みエラー（%d 行目）\n", EOS_TABLE_FILE, n+2 );
			exit( EXIT_FAILURE );
		}
	}
	fclose( fp );
	printf( "%s: 密度 %d 点 × 温度 %d 点 を読み込みました。\n", EOS_TABLE_FILE, NR, NT );
}


// 密度 rho の位置（表の番号 ir と、その間の重み w）を求める
static void RhoIndex( double rho, int *ir, double *w )
{
	double x;

	if( !( rho > 0. ) ){   // 密度が 0 以下や NaN になったら、計算が壊れているので止める
		fprintf( stderr, "エラー: 密度が不正な値 (%g) になりました。計算が不安定です。条件を見直してください。\n", rho );
		exit( EXIT_FAILURE );
	}
	x= ( log10( rho ) - LR0 ) / DLR;

	if( x < 0. ) x= 0.;                       // 表の範囲外は端の値を使う
	if( x > (double)(NR-1) ) x= (double)(NR-1);
	*ir= (int)x;
	if( *ir > NR-2 ) *ir= NR-2;
	*w= x - (double)(*ir);
}


// 密度 rho, 温度 T のときの比内部エネルギー [J/kg]（初期条件・境界条件で使う）
double EosEnergy( double rho, double T )
{
	int ir, it;
	double w, x, a;

	RhoIndex( rho, &ir, &w );
	x= ( T - T0 ) / DT;
	if( x < 0. ) x= 0.;
	if( x > (double)(NT-1) ) x= (double)(NT-1);
	it= (int)x;
	if( it > NT-2 ) it= NT-2;
	a= x - (double)it;

	return (1.-w)*(1.-a)*Etab[IDX(ir,it)] + (1.-w)*a*Etab[IDX(ir,it+1)]
	     + w*(1.-a)*Etab[IDX(ir+1,it)]    + w*a*Etab[IDX(ir+1,it+1)];
}


// 密度 rho と比内部エネルギー e から、温度・圧力・導電率を求める
void EosState( double rho, double e, double *T, double *p, double *sig, double *nel )
{
	int ir, it, lo, hi, mid;
	double w, a, e0, e1;

	RhoIndex( rho, &ir, &w );
	if( e != e ){   // NaN
		fprintf( stderr, "エラー: エネルギーが NaN になりました。計算が不安定です。条件を見直してください。\n" );
		exit( EXIT_FAILURE );
	}

	// その密度での e(T) は温度とともに単調に増えるので、二分探索で T を探す
	#define EW(k)	( (1.-w)*Etab[IDX(ir,(k))] + w*Etab[IDX(ir+1,(k))] )
	if( e <= EW(0) ){
		it= 0;  a= 0.;
	}
	else if( e >= EW(NT-1) ){
		it= NT-2;  a= 1.;
	}
	else{
		lo= 0;  hi= NT-1;
		while( hi - lo > 1 ){
			mid= (lo+hi)/2;
			if( EW(mid) > e ) hi= mid;
			else lo= mid;
		}
		it= lo;
		e0= EW(it);  e1= EW(it+1);
		a= ( e - e0 ) / ( e1 - e0 );
	}
	#undef EW

	*T= T0 + DT*( (double)it + a );
	*p= (1.-w)*(1.-a)*Ptab[IDX(ir,it)] + (1.-w)*a*Ptab[IDX(ir,it+1)]
	  + w*(1.-a)*Ptab[IDX(ir+1,it)]    + w*a*Ptab[IDX(ir+1,it+1)];
	*sig= (1.-w)*(1.-a)*Stab[IDX(ir,it)] + (1.-w)*a*Stab[IDX(ir,it+1)]
	    + w*(1.-a)*Stab[IDX(ir+1,it)]    + w*a*Stab[IDX(ir+1,it+1)];
	// 電子密度は密度にほぼ比例するので、表の密度と実際の密度の比で補正する
	*nel= ( (1.-w)*(1.-a)*Ntab[IDX(ir,it)]/pow(10.,LR0+DLR*ir) + (1.-w)*a*Ntab[IDX(ir,it+1)]/pow(10.,LR0+DLR*ir)
	      + w*(1.-a)*Ntab[IDX(ir+1,it)]/pow(10.,LR0+DLR*(ir+1)) + w*a*Ntab[IDX(ir+1,it+1)]/pow(10.,LR0+DLR*(ir+1)) ) * rho;
}


void EOS( void )
{
	int	i;
	double	U, e, Tg, p, sig, nel;

	for( i=0; i<=Imax; i++ ){

		// セル中心の速度（右端のセルは配列の外を読まないようにする）
		if( i < Imax ) U= 0.5*(uold[i]+uold[i+1]);
		else           U= uold[i];

		// --- 比内部エネルギー [J/kg] = 全エネルギー/密度 - 運動エネルギー ---
		e= Estar[i]/rhostar[i] - 0.5*U*U;

		EosState( rhostar[i], e, &Tg, &p, &sig, &nel );

		Temp[i]= Tg;   // Static Gas Temperature [K]
		Pressure[i]= p;   // Pressure [Pa]
		if( sig < 1.e-6 ) sig= 1.e-6;   // 0 で割らないように下限を設ける
		sigma[i]= sig;   // Electrical Conductivity [S/m]
		ne[i]= nel;   // Electron Density [m^-3]
	}
}
