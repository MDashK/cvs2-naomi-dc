/* The board's clock and serial number (the console's, on the Dreamcast), and the timer in
   microseconds. */
#include "system.h"
#include "work.h"

extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern char *strcpy( char *s1, const char *s2 ) ;

#ifdef TARGET_DC
#define RTC_DATE	SYS_RTC_DATE
#define rtc_get( date )	syRtcGetDate( date )
#else
#define RTC_DATE	NLA_RTC_DATE
#define rtc_get( date )	nlaGetRTC( date )
extern Sint32 syRtcDateToCount( NLA_RTC_DATE *date, Uint32 *count ) ;
#endif

static RTC_DATE rtc_date ;	/* the clock as last read */
static Uint32 rtc_tmr ;		/* the timer when the clock's second last changed */
static Uint32 rtc_sec ;		/* that second */
static char serial_buf[64] ;


/****************************************************************/
/*			Do nothing											*/
/****************************************************************/
void clock_dummy( void )
{
}

/****************************************************************/
void clock_dummy2( void )
{
}

/****************************************************************/
/*			The machine's name and serial number				*/
/****************************************************************/
int serial_get( char *buf )
{
	memset( serial_buf, 0, sizeof( serial_buf ) ) ;
#ifdef TARGET_DC
	strcpy( serial_buf, "DC" ) ;
	syCfgGetIndividualID( ( Sint8 * )&serial_buf[2] ) ;
#else
	strcpy( serial_buf, "NM" ) ;
	nlaGetSerialID( &serial_buf[2], &serial_buf[19] ) ;
#endif
	memcpy( buf, serial_buf, sizeof( serial_buf ) ) ;
	return 0 ;
}

/****************************************************************/
/*			The clock's date									*/
/****************************************************************/
int rtc_date_get( SYS_RTC_DATE *date )
{
	RTC_DATE rtc ;

	rtc_get( &rtc ) ;
	date->year = rtc.year ;
	date->month = rtc.month ;
	date->day = rtc.day ;
	date->hour = rtc.hour ;
	date->minute = rtc.minute ;
	date->second = rtc.second ;
	date->dayofweek = rtc.dayofweek ;
	return 0 ;
}

/****************************************************************/
/*			The timer in microseconds							*/
/****************************************************************/
Uint32 tmr_micro_get( void )
{
	return syTmrCountToMicro( syTmrGetCount() ) ;
}

/****************************************************************/
/*			The clock's second, and the microseconds since it	*/
/*			changed												*/
/****************************************************************/
int rtc_time_get( RTC_TIME *tm )
{
	Uint32 sec, now, usec ;

#ifdef TARGET_DC
	if( rtc_get( &rtc_date ) == 0 ){
		syRtcDateToCount( &rtc_date, &sec ) ;
		tm->sec = sec ;
		now = syTmrGetCount() ;
		if( rtc_sec != sec ){
			rtc_sec = sec ;
			rtc_tmr = now ;
			tm->usec = 0 ;
		}
		else {
			usec = syTmrDiffCount( rtc_tmr, now ) ;
			usec = syTmrCountToMicro( usec ) ;
			tm->usec = usec > 999999 ? 999999 : usec ;
		}
		return 0 ;
	}
	return -1 ;
#else
	rtc_get( &rtc_date ) ;
	syRtcDateToCount( &rtc_date, &sec ) ;
	tm->sec = sec ;
	now = syTmrGetCount() ;
	if( rtc_sec != sec ){
		rtc_sec = sec ;
		rtc_tmr = now ;
		tm->usec = 0 ;
	}
	else {
		usec = syTmrDiffCount( rtc_tmr, now ) ;
		usec = syTmrCountToMicro( usec ) ;
		tm->usec = usec > 999999 ? 999999 : usec ;
	}
	return 0 ;
#endif
}
