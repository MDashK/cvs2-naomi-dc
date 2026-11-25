/* pppcon: runs a login script over the modem before PPP starts (DIAL, SEND, WAIT and DELAY, with
   %t, %u, %p and %i standing for the open request's number, login, password and sign-up), and copies
   the addresses IPCP settled on for the library's callers. */

#define NULL	( ( void * )0 )

#define strcpy( dst, src )	_builtin_strcpy( dst, src )
#define strcmp( s1, s2 )	_builtin_strcmp( s1, s2 )

/* the script's commands, in ArgTypeTbl */
#define CMD_DIAL	0
#define CMD_SEND	1
#define CMD_WAIT	2
#define CMD_DELAY	3

/* an argument's type */
#define ARG_STR		0
#define ARG_NUM		1

#define DIAL_TONE	0		/* PPP_TELEPHONE's dialtype; else pulse */

/* what a command answers, as PPP_LastError takes it (AvepppErrorBusy, NoDialTone, Script) */
#define SCR_OK		0
#define SCR_BUSY	2		/* busy, an error or delayed */
#define SCR_NOLINE	3		/* no carrier or no dial tone */
#define SCR_ERROR	4

#define LINE_LEN	256
#define ARG_MAX		4

/* the telephone's settings */
typedef struct {
	short dialtype;			/* DIAL_TONE, else pulse */
	short outside_line;
	short timeout;			/* seconds */
	short dial_retry;
	short dial_interval;
	char *outside_number;
	long reserved_1;
	long reserved_2;
} PPP_TELEPHONE;

/* an open request */
typedef struct {
	void *serial;
	PPP_TELEPHONE *telephone;
	void *connection;
	char *login_script1;
	char *login_script2;
	char *telephone_number;
	char *login;
	char *password;
	char *signup;
	long reserved_1;
	long reserved_2;
} PPP_OPEN_PARAM;

/* PP_GetPPPStatus' */
typedef struct {
	unsigned char my_ip[4];
	unsigned char his_ip[4];
	unsigned char my_dns1[4];
	unsigned char my_dns2[4];
	unsigned char his_dns1[4];
	unsigned char his_dns2[4];
	long unk_18;
	long unk_1C;
	long unk_20[4];
	long unk_30;
	short unk_34;
	long unk_38;
	long unk_3C;
	short unk_40[4];
	short unk_48;
	short unk_4A;
	short unk_4C;
	short unk_4E;
	short unk_50;
} PPP_STATUS;

/* the same, kept for the library's callers */
typedef struct {
	unsigned char my_ip[4];
	unsigned char his_ip[4];
	unsigned char my_dns1[4];
	unsigned char my_dns2[4];
	unsigned char his_dns1[4];
	unsigned char his_dns2[4];
	long unk_18;
	long unk_1C;
	short unk_20[4];
	short unk_28;
	short unk_2A;
	long unk_2C;
	long unk_30;
	short unk_34[4];
	short unk_3C;
	short unk_3E;
	short unk_40;
	short unk_42;
	short unk_44;
} PPP_ADDR_INFO;

/* a command's arguments */
typedef struct {
	long n;
	long type[ARG_MAX];
} ARG_TYPE;

void PP_OS_CriticalLock( void );
void PP_OS_CriticalUnLock( void );
void PP_OS_Yield( void );
unsigned long PP_GetTimeLow( void );
short PP_direct_pk_send( char *buf, short len );
short PP_direct_pk_recv( char *buf, short n );
short PP_direct_pk_stat( unsigned short *len );
short PP_GetPPPStatus( PPP_STATUS *st );
short PP_strnicmp( char *s1, char *s2, short n );
void *memset( void *dst, int c, unsigned long n );
void *memmove( void *dst, const void *src, unsigned long n );
char *strcat( char *dst, const char *src );
unsigned long strlen( const char *s );
int strncmp( const char *s1, const char *s2, unsigned long n );

short WaitNstrRecv( char *buf, short n );
short get_line( unsigned char *src, unsigned char *dst, unsigned char **next );
short get_word( unsigned char *src, unsigned char *word, unsigned char **next );
short sp_skip( unsigned char *s );
short get_cmdno( char *word );
void get_arg( long cmd, long n, unsigned char *word, long *nstr, long *nnum );
short go_dial( PPP_TELEPHONE *tel );
short go_send( void );
short go_wait( PPP_TELEPHONE *tel );
short go_delay( PPP_TELEPHONE *tel );
short WaitString( char *str, short len, short timeout );
short WaitStringConnect( short timeout );
static void rx_flush( void );

extern long PPP_CloseRequest;

const ARG_TYPE ArgTypeTbl[] = {
	{ 1, { ARG_STR } },					/* DIAL number */
	{ 1, { ARG_STR } },					/* SEND string */
	{ 2, { ARG_STR, ARG_NUM } },		/* WAIT string, seconds */
	{ 1, { ARG_NUM } },					/* DELAY seconds */
};

char *scr_command[] = { "DIAL", "dial", "SEND", "send", "WAIT", "wait", "DELAY", "delay", NULL };
char *scr_macro[] = { "%t", "%u", "%p", "%i", "%%", NULL };

static long unk_00[2];			/* not used */
static char *macro_val[6];		/* what each of scr_macro stands for */
long PP_ConnectRate;
unsigned long pp_wait_time_start;
unsigned long pp_wait_time_count;
PPP_ADDR_INFO _ppp_info;
char *argp[ARG_MAX];			/* the command's arguments */
char argstr[ARG_MAX][LINE_LEN];
short argnum[ARG_MAX];

/* runs a script; answers 0 or what the failing command answered */
short PP_GoScript( char *script, PPP_OPEN_PARAM *p )
{
	unsigned char *sp;
	unsigned char *lp;
	const ARG_TYPE *tbl;
	long nstr;
	long nnum;
	long i;
	long cmd;
	short ret;
	unsigned char line[LINE_LEN];
	unsigned char word[LINE_LEN];

	if( 0 ) { macro_val[5] = argstr[1] ; macro_val[5] = argstr[1] ; }	/* left out of the build */
	macro_val[0] = p->telephone_number;
	macro_val[1] = p->login;
	macro_val[2] = p->password;
	macro_val[3] = p->signup;
	macro_val[4] = "%";
	rx_flush();
	sp = ( unsigned char * )script;
	for( ;; ){
		argp[0] = argp[1] = argp[2] = argp[3] = NULL;
		if( !get_line( sp, line, &sp ) )
			break;
		lp = line;
		if( !get_word( line, word, &lp ) )
			continue;
		cmd = get_cmdno( ( char * )word );
		if( cmd == -1 ){
			rx_flush();
			return SCR_ERROR;
		}
		nstr = 0;
		nnum = 0;
		for( i = 0, tbl = &ArgTypeTbl[cmd] ; i < tbl->n ; i++ ){
			if( !get_word( lp, word, &lp ) )
				break;
			get_arg( cmd, i, word, &nstr, &nnum );
		}
		switch( cmd ){
		case CMD_DIAL:
			ret = go_dial( p->telephone );
			break;
		case CMD_SEND:
			ret = go_send();
			break;
		case CMD_WAIT:
			ret = go_wait( p->telephone );
			break;
		case CMD_DELAY:
			ret = go_delay( p->telephone );
			break;
		default:
			ret = SCR_ERROR;
			break;
		}
		if( ret ){
			rx_flush();
			return ret;
		}
	}
	if( 0 ) if( p ) ;	/* left out of the build */
	rx_flush();
	return SCR_OK;
}

/* reads n bytes from the modem, giving up when the link is closed or the wait runs out */
short WaitNstrRecv( char *buf, short n )
{
	unsigned short len;
	long i;
	char c[1];

	for( i = 0 ; i < n ; ){
		PP_direct_pk_stat( &len );
		if( len && !PP_direct_pk_recv( c, 1 ) ){
			buf[i++] = *c;
		}else{
			if( PPP_CloseRequest || !pp_wait_time_count
			 || PP_GetTimeLow() - pp_wait_time_start > pp_wait_time_count ){
				pp_wait_time_count = 0;
				return -1;
			}
			PP_OS_CriticalUnLock();
			PP_OS_Yield();
			PP_OS_CriticalLock();
		}
	}
	return 0;
}

/* throws away what the modem has sent */
static void rx_flush( void )
{
	unsigned short len;
	char c[1];

	for( ;; ){
		if( PP_direct_pk_stat( &len ) )
			break;
		if( !len )
			break;
		if( PP_direct_pk_recv( c, 1 ) )
			break;
	}
}

/* copies the script's next line to dst */
short get_line( unsigned char *src, unsigned char *dst, unsigned char **next )
{
	long c;

	if( !*src )
		return 0;
	while( ( c = *src++ ) != 0 ){
		if( c == '\n' ){
			src++;
			break;
		}
		*dst++ = c;
	}
	src--;
	*dst = 0;
	*next = src;
	return 1;
}

/* copies the line's next word, or quoted string, to word */
short get_word( unsigned char *src, unsigned char *word, unsigned char **next )
{
	long c;
	long esc;
	long hex;
	long val;

	src += sp_skip( src );
	if( !*src )
		return 0;
	if( *src == '"' ){
		val = hex = esc = 0;
		src++;
		while( ( c = *src++ ) != 0 && c != '\n' ){
			if( hex ){
				if( c >= '0' && c <= '9' ){
					val = val * 16 + c - '0';
					if( --hex == 0 )
						;	/* the last digit: on to the store */
					else
						continue;
				}else if( c >= 'a' && c <= 'f' ){
					val = val * 16 + c - '0' + 10;
					if( --hex == 0 )
						;	/* the last digit: on to the store */
					else
						continue;
				}else{
					hex = 0;
					continue;
				}
			}else if( esc ){
				if( c == 'r' )
					*word++ = '\r';
				else if( c == 'n' )
					*word++ = '\n';
				else if( c == '\\' )
					*word++ = '\\';
				else if( c == '"' )
					*word++ = '"';
				else{
					if( c == 'x' ){
						val = 0;
						hex = 2;
					}
					esc = 0;
					continue;
				}
				esc = 0;
				continue;
			}else if( c == '\\' ){
				esc = 1;
				continue;
			}else if( c == '"' ){
				src++;
				break;
			}
			*word++ = c;
		}
	}else{
		while( ( c = *src++ ) != 0 && c != '\n' ){
			if( c == ' ' || c == ',' || c == '"' )
				break;
			*word++ = c;
		}
	}
	src--;
	*word = 0;
	src += sp_skip( src );
	if( *src == ',' )
		src++;
	*next = src;
	return 1;
}

/* the spaces at s */
short sp_skip( unsigned char *s )
{
	short n;

	for( n = 0 ; *s++ == ' ' ; n++ )
		;
	return n;
}

/* the command a word names, or -1 */
short get_cmdno( char *word )
{
	long i;

	for( i = 0 ; scr_command[i] != NULL ; i++ ){
		if( !strcmp( word, scr_command[i] ) )
			break;
	}
	if( scr_command[i] == NULL )
		return -1;
	return i / 2;
}

/* keeps a command's nth argument, a string or a number */
void get_arg( long cmd, long n, unsigned char *word, long *nstr, long *nnum )
{
	long i;
	long num;
	long k;

	if( ArgTypeTbl[cmd].type[n] == ARG_STR ){
		k = *nstr;
		strcpy( argstr[k], ( char * )word );
		argp[n] = argstr[k];
		*nstr = k + 1;
	}
	if( ArgTypeTbl[cmd].type[n] == ARG_NUM ){
		k = *nnum;
		for( num = i = 0 ; word[i] ; i++ ){
			num *= 10;
			num += word[i] - '0';
		}
		argnum[k] = num;
		argp[n] = ( char * )&argnum[k];
		*nnum = k + 1;
	}
}

/* DIAL: dials the number and waits for the modem to connect */
short go_dial( PPP_TELEPHONE *tel )
{
	char buf[LINE_LEN];
	long len;
	long i;
	long k;

	buf[0] = 0;
	if( tel->dialtype == DIAL_TONE )
		strcpy( buf, "ATDT" );
	else
		strcpy( buf, "ATDP" );
	if( tel->outside_line )
		strcat( buf, tel->outside_number );
	len = strlen( buf );
	for( i = 0 ; argp[0][i] ; ){
		for( k = 0 ; scr_macro[k] != NULL ; k++ ){
			if( !strncmp( scr_macro[k], &argp[0][i], strlen( scr_macro[k] ) ) )
				break;
		}
		if( scr_macro[k] == NULL ){
			buf[len] = argp[0][i];
			len++;
			i++;
		}else{
			strcat( &buf[len], macro_val[k] );
			len += strlen( macro_val[k] );
			i += strlen( scr_macro[k] );
		}
	}
	if( len > 0 && buf[len - 1] != '\r' )
		buf[len++] = '\r';
	buf[len] = 0;
	rx_flush();
	if( PP_direct_pk_send( buf, strlen( buf ) ) )
		return SCR_ERROR;
	return WaitStringConnect( tel->timeout );
}

/* SEND: sends the string */
short go_send( void )
{
	char buf[LINE_LEN];
	long len;
	long i;
	long k;

	buf[0] = 0;
	i = len = 0;
	while( argp[0][i] ){
		for( k = 0 ; scr_macro[k] != NULL ; k++ ){
			if( !strncmp( scr_macro[k], &argp[0][i], strlen( scr_macro[k] ) ) )
				break;
		}
		if( scr_macro[k] == NULL ){
			buf[len] = argp[0][i];
			len++;
			i++;
		}else{
			strcat( &buf[len], macro_val[k] );
			len += strlen( macro_val[k] );
			i += strlen( scr_macro[k] );
		}
	}
	buf[len] = 0;
	rx_flush();
	if( PP_direct_pk_send( buf, strlen( buf ) ) )
		return SCR_ERROR;
	return SCR_OK;
}

/* WAIT: waits for the string, for the seconds given or the telephone's time out */
short go_wait( PPP_TELEPHONE *tel )
{
	char buf[LINE_LEN];
	long len;
	long i;
	long k;
	short timeout;
	short *num;

	buf[0] = 0;
	len = 0;
	i = 0;
	while( argp[0][i] ){
		for( k = 0 ; scr_macro[k] != NULL ; k++ ){
			if( !strncmp( scr_macro[k], &argp[0][i], strlen( scr_macro[k] ) ) )
				break;
		}
		if( scr_macro[k] == NULL ){
			buf[len] = argp[0][i];
			len++;
			i++;
		}else{
			strcat( &buf[len], macro_val[k] );
			len += strlen( macro_val[k] );
			i += strlen( scr_macro[k] );
		}
	}
	buf[len] = 0;
	if( argp[1] == NULL )
		timeout = tel->timeout;
	else{
		num = ( short * )argp[1];
		timeout = *num;
	}
	if( WaitString( buf, strlen( buf ), timeout ) )
		return SCR_ERROR;
	return SCR_OK;
}

/* DELAY: waits the seconds given, or the telephone's time out */
short go_delay( PPP_TELEPHONE *tel )
{
	unsigned long start;
	unsigned long ms;
	short ret;

	start = PP_GetTimeLow();
	ret = SCR_OK;
	if( argp[0] == NULL )
		ms = tel->timeout * 1000;
	else
		ms = *( short * )argp[0] * 1000;
	for( ;; ){
		if( PPP_CloseRequest ){
			ret = SCR_ERROR;
			break;
		}
		if( PP_GetTimeLow() - start > ms )
			break;
		PP_OS_CriticalUnLock();
		PP_OS_Yield();
		PP_OS_CriticalLock();
	}
	return ret;
}

/* waits for the modem to send str */
short WaitString( char *str, short len, short timeout )
{
	char buf[LINE_LEN];

	pp_wait_time_start = PP_GetTimeLow();
	pp_wait_time_count = timeout * 1000;
	if( len > sizeof( buf ) )
		len = sizeof( buf );
	if( WaitNstrRecv( buf, len ) )
		return -1;
	while( PP_strnicmp( buf, str, len ) ){
		memmove( buf, buf + 1, len - 1 );
		if( WaitNstrRecv( buf + len - 1, 1 ) )
			return -1;
	}
	return 0;
}

/* waits for the modem's answer to a dial, and takes the rate from a CONNECT */
short WaitStringConnect( short timeout )
{
	unsigned char buf[64];
	unsigned char *p;
	long c;
	long i;

	pp_wait_time_start = PP_GetTimeLow();
	pp_wait_time_count = timeout * 1000;
	memset( buf, 0, sizeof( buf ) );
	for( ;; ){
		memmove( buf, &buf[1], sizeof( buf ) - 1 );
		if( WaitNstrRecv( ( char * )&buf[sizeof( buf ) - 1], 1 ) )
			return SCR_ERROR;
		if( !PP_strnicmp( ( char * )&buf[sizeof( buf ) - 7], "CONNECT", 7 ) )
			break;
		if( !PP_strnicmp( ( char * )&buf[sizeof( buf ) - 4], "BUSY", 4 ) )
			return SCR_BUSY;
		if( !PP_strnicmp( ( char * )&buf[sizeof( buf ) - 5], "ERROR", 5 ) )
			return SCR_BUSY;
		if( !PP_strnicmp( ( char * )&buf[sizeof( buf ) - 7], "DELAYED", 7 ) )
			return SCR_BUSY;
		if( !PP_strnicmp( ( char * )&buf[sizeof( buf ) - 10], "NO CARRIER", 10 ) )
			return SCR_NOLINE;
		if( !PP_strnicmp( ( char * )&buf[sizeof( buf ) - 11], "NO DIALTONE", 11 ) )
			return SCR_NOLINE;
	}
	PP_ConnectRate = 0;
	for( i = 0 ; i < sizeof( buf ) - 1 ; i++ ){
		if( WaitNstrRecv( ( char * )&buf[i], 1 ) )
			return SCR_ERROR;
		if( buf[i] == '\r' )
			break;
	}
	buf[i] = 0;
	p = buf + sp_skip( buf );
	for( ;; ){
		c = *p++;
		if( c < '0' || c > '9' )
			break;
		PP_ConnectRate = PP_ConnectRate * 10 + c - '0';
	}
	return SCR_OK;
}

/* copies the addresses and counts IPCP settled on to _ppp_info */
void get_ppp_info( void )
{
	PPP_STATUS st;
	short i;
	short ret;

	ret = PP_GetPPPStatus( &st );
	if( ret )
		return;
	for( i = 0 ; i < 4 ; i++ ){
		_ppp_info.my_ip[i] = st.my_ip[i];
		_ppp_info.his_ip[i] = st.his_ip[i];
		_ppp_info.my_dns1[i] = st.my_dns1[i];
		_ppp_info.my_dns2[i] = st.my_dns2[i];
		_ppp_info.his_dns1[i] = st.his_dns1[i];
		_ppp_info.his_dns2[i] = st.his_dns2[i];
	}
	_ppp_info.unk_18 = st.unk_18;
	_ppp_info.unk_1C = st.unk_1C;
	for( i = 0 ; i < 4 ; i++ ){
		_ppp_info.unk_20[i] = st.unk_20[i];
		_ppp_info.unk_34[i] = st.unk_40[i];
	}
	_ppp_info.unk_28 = st.unk_30;
	_ppp_info.unk_2A = st.unk_34;
	_ppp_info.unk_2C = st.unk_38;
	_ppp_info.unk_30 = st.unk_3C;
	_ppp_info.unk_3C = st.unk_48;
	_ppp_info.unk_3E = st.unk_4A;
	_ppp_info.unk_40 = st.unk_4C;
	_ppp_info.unk_42 = st.unk_4E;
	_ppp_info.unk_44 = st.unk_50;
}
