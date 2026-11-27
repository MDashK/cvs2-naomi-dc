/* port_prefix.h: included before every game file in a host build. It stands in for what SHC
   supplied: its built-in routines, and the single-precision float of -fpu=single. */
#ifndef PORT_PREFIX_H
#define PORT_PREFIX_H

#define HOST_PORT 1
#define _STRICT_UNION_ 1
#define __DEV_TYPE_DC__ 1

/* where the host maps the game's main RAM (the decomp's RAM_ADRS): an address, or with CVS2_RAM_SYMBOL the host's
   array of that name, wherever the loader puts it (the Vita, which maps nothing at an address of its own choosing) */
#ifdef CVS2_RAM_SYMBOL
extern char CVS2_RAM_SYMBOL[] ;
#undef CVS2_RAM_BASE
#define CVS2_RAM_BASE ( ( unsigned int )( CVS2_RAM_SYMBOL ) )
#endif
#ifndef CVS2_RAM_BASE
#define CVS2_RAM_BASE 0x0C000000
#endif
#define HOST_RAM_BASE CVS2_RAM_BASE

int host_get_imask( void ) ;
void host_set_imask( int mask ) ;
#define _builtin_get_imask()		host_get_imask()
#define _builtin_set_imask( m )		host_set_imask( m )
#define _builtin_get_fpscr()		0x00040001
#define _builtin_set_fpscr( v )		( ( void )( v ) )
#define _builtin_sqrtf( x )		__builtin_sqrtf( x )
#define _builtin_fabsf( x )		__builtin_fabsf( x )
#define _builtin_strcpy( d, s )		__builtin_strcpy( d, s )
#define _builtin_strcmp( a, b )		__builtin_strcmp( a, b )

/* SHC's FMAC, c + a * b with one rounding: port/tools/fmac.py writes the sums SHC fused this way. The
   product of two floats is exact in a double; the double is then rounded to a float, as Flycast does it */
#if defined( CVS2_FMAC_OFF )
/* a multiply and an add, each rounded, as Flycast Dojo's dynarec runs fmac (the Fightcade checks' build) */
static __inline__ float host_fmac( float a, float b, float c )
{
	float p = a * b ;
	return p + c ;
}
#elif defined( __psp__ )
float host_fmac( float a, float b, float c ) ;	/* port/sys/fmac_int.c */
#else
static __inline__ float host_fmac( float a, float b, float c )
{
	return ( float )( ( double )a * b + c ) ;
}
#endif
/* its operands in the order SHC's code takes them, as a call's arguments are in no set order */
#define FMAC( a, b, c )		__extension__ ( { float fmac_a = ( a ) ; float fmac_b = ( b ) ; host_fmac( fmac_a, fmac_b, c ) ; } )

/* a float made unsigned as SHC's code makes it: 2^32 off a value of 2^31 or more, then truncated as an
   int, so a negative wraps (ARM's own conversion stops it at 0); port/data/arm_u32.tsv lists the uses */
static __inline__ unsigned sh_u32( float f )
{
	if( !( 2147483648.0f > f ) ) f -= 4294967296.0f ;
	return ( unsigned )( int )f ;
}

/* a float made int as the SH-4's ftrc makes it: past the int's range it stops at the end (x86's conversion gives
   0x80000000 at both ends, ARM's gives 0 for a NaN); port/data/sh_int.tsv lists the uses that can be past it */
static __inline__ int sh_int( float f )
{
	if( f != f || f < -2147483648.0f ) return ( int )0x80000000u ;
	if( f >= 2147483648.0f ) return 0x7fffffff ;
	return ( int )f ;
}

#endif
