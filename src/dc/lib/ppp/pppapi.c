/* pppapi: the PPP library's calls: takes an open request's parameters, dials and brings the link up
   (modem, login scripts, LCP, authentication, IPCP), closes it and reports its state. */

#define strcpy( dst, src )	_builtin_strcpy( dst, src )

/* pppcall's commands */
#define PPP_OPEN	0
#define PPP_CLOSE	1
#define PPP_STATUS	2
#define PPP_INFO	3
#define PPP_BAD_CMD	-99	/* what pppcall answers another */

/* PPP_ConnectionStatus */
#define PPP_UNUSED		0
#define PPP_OPEN_STANDBY	1
#define PPP_DIALING		2
#define PPP_AUTHEN		3
#define PPP_ESTABLISHED		4
#define PPP_DISCONNECTED	5
#define PPP_CLOSE_STANDBY	6
#define PPP_ONHOOKING		7
#define PPP_FAIL		8

/* PPP_LastError (AvepppError*): 2 to 4 are also what a login script's command answers */
#define PPP_ERR_MODEM	1
#define PPP_ERR_BUSY	2
#define PPP_ERR_NODIALTONE	3	/* no carrier once the scripts are done */
#define PPP_ERR_SCRIPT	4
#define PPP_ERR_LCP	5
#define PPP_ERR_AUTH	6
#define PPP_ERR_IPCP	7
#define PPP_ERR_TCP	8

#define PPP_AUTH_REFUSED	-18	/* the peer refused the login */

/* PPP_CONNECTION's recognize: how the login is made */
#define PPP_AUTH_PAP	0
#define PPP_AUTH_CHAT	1	/* by the login script */
#define PPP_AUTH_CHAP	2
#define PPP_AUTH_LCP	4	/* whichever LCP settles on */
#define PPP_AUTH_MASK	0x7F
#define LCP_AUTH_PAP	0x80	/* lcp.recognize after LCP */
#define LCP_AUTH_CHAP	0x82

#define NETMASK		0xFFFFFF	/* 255.255.255.0, low byte first */

/* the serial port's settings */
typedef struct {
	short speed;
	short stop;
	short parity;
	short databit;
	short flow;
	long reserved_1;
	long reserved_2;
} PPP_SERIAL;

/* the telephone's */
typedef struct {
	short dialtype;
	short outside_line;
	short timeout;			/* seconds */
	short dial_retry;
	short dial_interval;
	char *outside_number;
	long reserved_1;
	long reserved_2;
} PPP_TELEPHONE;

/* the link's */
typedef struct {
	unsigned long his_ip;
	unsigned long my_ip;
	short recognize;		/* how the login is checked: 0 PAP, 1 a script, 2 CHAP, 4 as the peer asks */
	short mru;
	long magic_number;
	short acfcomp;
	short protocomp;
	short vjcomp;
	long reserved_1;
	long reserved_2;
} PPP_CONNECTION;

/* an open request */
typedef struct {
	PPP_SERIAL *serial;
	PPP_TELEPHONE *telephone;
	PPP_CONNECTION *connection;
	char *login_script1;		/* the modem's */
	char *login_script2;		/* the provider's */
	char *telephone_number;
	char *login;
	char *password;
	char *signup;
	long reserved_1;
	long reserved_2;
} PPP_OPEN_PARAM;

/* what PPP_STATUS reports */
typedef struct {
	unsigned long his_ip;
	unsigned long my_ip;
	short phase;			/* PPP_ConnectionStatus */
	long baud_rate;
	short port_inuse;
	short last_error;
} PPP_STATUS_INFO;

/* LCP's options, for PP_pkd_lcp_open */
typedef struct {
	long unk_00;
	short acfcomp;
	unsigned short recognize;
	long magic_number;
	short mru;
	short protocomp;
	char *login;
	char *password;
} PPP_LCP_PARAM;

/* what PPP_INFO reports */
typedef struct {
	long unk_00;
	long unk_04;
	short unk_08;
	short unk_0A;
	short unk_0C;
	long unk_10;
	long unk_14;
	short unk_18;
	short unk_1A;
	short unk_1C;
	short unk_1E;
	short unk_20;
	short unk_22;
} PPP_LINK_INFO;

/* IPCP's addresses */
typedef struct {
	long unk_00[2];
	unsigned long my_ip;
	unsigned long his_ip;
	long unk_10[2];
	unsigned long my_dns1;
	unsigned long my_dns2;
	long unk_20[17];
	unsigned long his_dns1;
	unsigned long his_dns2;
} PPP_IPCP;

/* a protocol's state machine */
typedef struct {
	char unk_00[48];
	PPP_IPCP *addr;			/* the options it settled on */
} PPP_FSM;

/* the link (pppcon) */
typedef struct {
	char up;
	char unk_01[107];
	PPP_FSM ipcp;
	char unk_A0[60];
	long unk_DC;
	long unk_E0;
	long unk_E4;
	short unk_E8;
	short unk_EA;
	short unk_EC;
	short unk_EE;
	long unk_F0;
	long unk_F4;
	long unk_F8;
	short unk_FC;
	short unk_FE;
	short unk_100;
	short unk_102;
	short unk_104;
	short unk_106;
	short unk_108;
} PPP_STR;

/* the addresses IPCP settled on, low byte first (pppcon) */
typedef struct {
	unsigned char my_ip[4];
	unsigned char his_ip[4];
} PPP_ADDR_INFO;

void PP_OS_CriticalLock( void );
void PP_OS_CriticalUnLock( void );
void PP_OS_Yield( void );
void PP_OS_WaitMs( long ms );
unsigned long PP_GetTimeLow( void );
short PP_pkd_ppp_up( long unk_0, long unk_1, short parity, short stop, short speed, short databit );
short PP_GoScript( char *script, PPP_OPEN_PARAM *param );
unsigned short PP_ComLineSence( void );
void PP_ComClose( void );
short PP_pkd_lcp_open( PPP_LCP_PARAM *lcp );
void PP_pkd_ipcp_standby( short vjcomp, unsigned long my_ip, unsigned long his_ip, unsigned long my_dns1,
	unsigned long my_dns2, unsigned long his_dns1, unsigned long his_dns2 );
short PP_pkd_pap_open( char *login, char *password );
short PP_pkd_chap_open( char *login, char *password );
short PP_pkd_ipcp_open( void );
void PP_pkd_ppp_close( void );
void _PP_delay( long ms );
void get_ppp_info( void );
void PP_getconfig( void );
short PP_ifconfig( unsigned long addr, unsigned long mask );
void PP_ifconfigdown( unsigned long addr, unsigned long mask );
void PP_addroute( unsigned long gw );
void PP_delroute( unsigned long gw );
unsigned long strlen( const char *s );

extern PPP_STR PP_ppp_str;
extern long PP_ConnectRate;
extern PPP_ADDR_INFO _ppp_info;

static long ppp_open( PPP_OPEN_PARAM *param );
static long ppp_close( void );
static long ppp_status( PPP_STATUS_INFO *st );
static long ppp_info( PPP_LINK_INFO *info );

long PPP_ConnectionStatus = 0;
long PPP_OpenRequest = 0;
long PPP_CloseRequest = 0;
long PPP_Executing = 0;			/* an open request is being served */
long PPP_LastError = 0;
long PPP_ComUsing = 0;			/* the modem is open */
long PPP_GeneralTimeOut = 0;		/* when the login began */
long PPP_TcpUped = 0;			/* the interface is configured */

static char ppp_unk_00[5];
char tcp_his_ip_addr[4];
static PPP_SERIAL ppp_serial;
static PPP_TELEPHONE ppp_telephone;
static char ppp_outside_number[0x40];
static PPP_CONNECTION ppp_connection;
static PPP_OPEN_PARAM ppp_param;	/* the request being served, pointing at the copies */
char store_login_script1[0x200];
char store_login_script2[0x400];
char store_login_script3[0x200];	/* the disconnect script */
static char ppp_telephone_number[0x40];
static char ppp_login[0x40];
static char ppp_password[0x40];
unsigned long PP_ParamMyIp;
unsigned long PP_ParamHisIp;
unsigned long PP_ParamMyDns1;
unsigned long PP_ParamMyDns2;
unsigned long PP_ParamHisDns1;
unsigned long PP_ParamHisDns2;

long pppcall( long cmd, PPP_OPEN_PARAM *param, void *buf )
{
	long ret;

	switch( cmd ){
	case PPP_OPEN:
		ret = ppp_open( param );
		break;
	case PPP_CLOSE:
		ret = ppp_close();
		break;
	case PPP_STATUS:
		PP_OS_CriticalLock();
		ret = ppp_status( buf );
		PP_OS_CriticalUnLock();
		break;
	case PPP_INFO:
		PP_OS_CriticalLock();
		ret = ppp_info( buf );
		PP_OS_CriticalUnLock();
		break;
	default:
		ret = PPP_BAD_CMD;
		break;
	}
	return ret;
}

/* takes a copy of the request for ppp_open_sub */
static long ppp_open( PPP_OPEN_PARAM *param )
{
	PPP_OPEN_PARAM *p;

	PP_OS_CriticalLock();
	if( !PPP_Executing ){
		PPP_Executing = 1;
		PPP_LastError = 0;
		p = param;
		ppp_serial = *p->serial;
		ppp_telephone = *p->telephone;
		strcpy( ppp_outside_number, p->telephone->outside_number );
		ppp_telephone.outside_number = ppp_outside_number;
		ppp_connection = *p->connection;
		strcpy( store_login_script1, p->login_script1 );
		strcpy( store_login_script2, p->login_script2 );
		strcpy( ppp_telephone_number, p->telephone_number );
		strcpy( ppp_login, p->login );
		strcpy( ppp_password, p->password );
		ppp_param.serial = &ppp_serial;
		ppp_param.telephone = &ppp_telephone;
		ppp_param.connection = &ppp_connection;
		ppp_param.login_script1 = store_login_script1;
		ppp_param.login_script2 = store_login_script2;
		ppp_param.telephone_number = ppp_telephone_number;
		ppp_param.login = ppp_login;
		ppp_param.password = ppp_password;
		PPP_ConnectionStatus = PPP_OPEN_STANDBY;
		PPP_OpenRequest = 1;
	}
	PP_OS_CriticalUnLock();
	return 0;
}

/* the open is to be given up: closed, disconnected or out of time */
long ppp_is_abort( void )
{
	return PPP_ConnectionStatus == PPP_DISCONNECTED || PPP_CloseRequest
	 || PP_GetTimeLow() - PPP_GeneralTimeOut > ppp_param.telephone->timeout * 1000;
}

/* brings the link up for the request taken */
short ppp_open_sub( void )
{
	PPP_OPEN_PARAM *p;
	long err;
	short ret;
	short i;
	unsigned long start, limit;
	unsigned long my_ip, his_ip;
	PPP_LCP_PARAM lcp;
	unsigned long mask;

	p = &ppp_param;
	PPP_OpenRequest = 0;
	PPP_TcpUped = 0;
	PPP_ConnectionStatus = PPP_DIALING;
	err = PP_pkd_ppp_up( 0, 0, p->serial->parity, p->serial->stop, p->serial->speed, p->serial->databit );
	if( err ){
		PPP_LastError = PPP_ERR_MODEM;
		PPP_ConnectionStatus = PPP_FAIL;
		return 0;
	}
	PP_OS_CriticalUnLock();
	PP_OS_WaitMs( 2000 );
	PP_OS_CriticalLock();
	err = PP_GoScript( p->login_script1, p );
	if( err ){
		PPP_LastError = PPP_ERR_MODEM;
		PPP_ConnectionStatus = PPP_FAIL;
		return 0;
	}
	ret = PP_GoScript( p->login_script2, p );
	if( ret ){
		PPP_LastError = ret;
		PPP_ConnectionStatus = PPP_FAIL;
		return 0;
	}
	limit = p->telephone->timeout * 1000;
	start = PP_GetTimeLow();
	for( ;; ){
		if( PP_ComLineSence() )
			break;
		if( PPP_CloseRequest || PP_GetTimeLow() - start > limit ){
			PPP_LastError = PPP_ERR_NODIALTONE;
			PPP_ConnectionStatus = PPP_FAIL;
			return 0;
		}
		PP_OS_CriticalUnLock();
		PP_OS_Yield();
		PP_OS_CriticalLock();
	}
	PP_OS_CriticalUnLock();
	PP_OS_WaitMs( 500 );
	PP_OS_CriticalLock();
	PPP_GeneralTimeOut = PP_GetTimeLow();
	PPP_ConnectionStatus = PPP_AUTHEN;

	lcp.unk_00 = 0xA0000;
	lcp.acfcomp = p->connection->acfcomp;
	lcp.recognize = p->connection->recognize;
	lcp.magic_number = p->connection->magic_number;
	lcp.mru = p->connection->mru;
	lcp.protocomp = p->connection->protocomp;
	lcp.login = p->login;
	lcp.password = p->password;
	ret = PP_pkd_lcp_open( &lcp );
	if( ret ){
		PPP_LastError = PPP_ERR_LCP;
		PPP_ConnectionStatus = PPP_FAIL;
		return 0;
	}
	PP_pkd_ipcp_standby( p->connection->vjcomp, PP_ParamMyIp, PP_ParamHisIp, PP_ParamMyDns1, PP_ParamMyDns2,
		PP_ParamHisDns1, PP_ParamHisDns2 );
	if( (p->connection->recognize & PPP_AUTH_MASK) == PPP_AUTH_PAP ){
		ret = PP_pkd_pap_open( p->login, p->password );
		if( ret == PPP_AUTH_REFUSED ){
			PPP_LastError = PPP_ERR_AUTH;
			PPP_ConnectionStatus = PPP_FAIL;
			return 0;
		}
		if( ret ){
			PPP_LastError = PPP_ERR_LCP;
			PPP_ConnectionStatus = PPP_FAIL;
			return 0;
		}
	}else if( (p->connection->recognize & PPP_AUTH_MASK) == PPP_AUTH_CHAP ){
		ret = PP_pkd_chap_open( p->login, p->password );
		if( ret == PPP_AUTH_REFUSED ){
			PPP_LastError = PPP_ERR_AUTH;
			PPP_ConnectionStatus = PPP_FAIL;
			return 0;
		}
		if( ret ){
			PPP_LastError = PPP_ERR_LCP;
			PPP_ConnectionStatus = PPP_FAIL;
			return 0;
		}
	}else if( (p->connection->recognize & PPP_AUTH_MASK) == PPP_AUTH_CHAT ){
		;	/* the script has logged in */
	}else if( (p->connection->recognize & PPP_AUTH_MASK) == PPP_AUTH_LCP ){
		if( lcp.recognize == LCP_AUTH_PAP ){
			ret = PP_pkd_pap_open( p->login, p->password );
			if( ret == PPP_AUTH_REFUSED ){
				PPP_LastError = PPP_ERR_AUTH;
				PPP_ConnectionStatus = PPP_FAIL;
				return 0;
			}
			if( ret ){
				PPP_LastError = PPP_ERR_LCP;
				PPP_ConnectionStatus = PPP_FAIL;
				return 0;
			}
		}else if( lcp.recognize == LCP_AUTH_CHAP ){
			_PP_delay( 100 );
			ret = PP_pkd_chap_open( p->login, p->password );
			if( ret == PPP_AUTH_REFUSED ){
				PPP_LastError = PPP_ERR_AUTH;
				PPP_ConnectionStatus = PPP_FAIL;
				return 0;
			}
			if( ret ){
				PPP_LastError = PPP_ERR_LCP;
				PPP_ConnectionStatus = PPP_FAIL;
				return 0;
			}
		}
	}
	ret = PP_pkd_ipcp_open();
	if( ret ){
		PPP_LastError = PPP_ERR_IPCP;
		PPP_ConnectionStatus = PPP_FAIL;
		return 0;
	}
	get_ppp_info();
	for( my_ip = 0, i = 3; i >= 0; i-- ){
		my_ip <<= 8;
		my_ip |= _ppp_info.my_ip[i];
	}
	mask = NETMASK;
	PP_OS_CriticalUnLock();
	ret = PP_ifconfig( my_ip, mask );
	PP_OS_CriticalLock();
	if( ret != 0 ){
		PPP_LastError = PPP_ERR_TCP;
		PPP_ConnectionStatus = PPP_FAIL;
		return 0;
	}
	for( his_ip = 0, i = 3; i >= 0; i-- ){
		his_ip <<= 8;
		his_ip |= _ppp_info.his_ip[i];
	}
	for( i = 0; i <= 3; i++ )
		tcp_his_ip_addr[i] = _ppp_info.his_ip[i];
	PP_OS_CriticalUnLock();
	PP_getconfig();
	PP_addroute( 0 );
	PP_OS_CriticalLock();
	PPP_TcpUped = 1;
	PPP_ConnectionStatus = PPP_ESTABLISHED;
	return 0;
}

/* asks for the link being opened to be closed */
static long ppp_close( void )
{
	PP_OS_CriticalLock();
	if( PPP_Executing ){
		PPP_CloseRequest = 1;
		PPP_ConnectionStatus = PPP_CLOSE_STANDBY;
	}
	PP_OS_CriticalUnLock();
	return 0;
}

/* takes the link down */
short ppp_close_sub( void )
{
	int i;
	unsigned long his_ip, my_ip;
	unsigned long mask;

	PPP_CloseRequest = 0;
	PPP_ConnectionStatus = PPP_ONHOOKING;
	for( his_ip = 0, i = 3; i >= 0; i-- ){
		his_ip <<= 8;
		his_ip |= _ppp_info.his_ip[i];
	}
	for( my_ip = 0, i = 3; i >= 0; i-- ){
		my_ip <<= 8;
		my_ip |= _ppp_info.my_ip[i];
	}
	mask = NETMASK;
	if( PPP_TcpUped ){
		PPP_TcpUped = 0;
		PP_OS_CriticalUnLock();
		PP_delroute( his_ip );
		PP_ifconfigdown( my_ip, mask );
		PP_OS_CriticalLock();
	}
	PP_pkd_ppp_close();
	if( strlen( store_login_script3 ) )
		PP_GoScript( store_login_script3, &ppp_param );
	if( PPP_ComUsing ){
		PP_ComClose();
		PPP_ComUsing = 0;
	}
	PPP_Executing = 0;
	PPP_OpenRequest = 0;
	PPP_CloseRequest = 0;
	PPP_ConnectionStatus = PPP_UNUSED;
	return 0;
}

static long ppp_status( PPP_STATUS_INFO *st )
{
	PPP_STR *ps;
	PPP_FSM *fsm;
	PPP_IPCP *ipcp;

	ps = &PP_ppp_str;
	fsm = &ps->ipcp;
	ipcp = fsm->addr;
	st->his_ip = ipcp->his_ip;
	st->my_ip = ipcp->my_ip;
	st->phase = ps->up == 0 ? PPP_DISCONNECTED : PPP_ConnectionStatus;
	st->baud_rate = PP_ConnectRate;
	st->last_error = PPP_LastError;
	st->port_inuse = PPP_Executing;
	return 0;
}

static long ppp_info( PPP_LINK_INFO *info )
{
	PPP_STR *ps;

	ps = &PP_ppp_str;
	if( !info )
		return -1;
	info->unk_00 = ps->unk_DC;
	info->unk_04 = ps->unk_E0;
	info->unk_08 = ps->unk_E8;
	info->unk_0A = ps->unk_EC;
	info->unk_0C = ps->unk_EE;
	info->unk_10 = ps->unk_F0;
	info->unk_14 = ps->unk_F4;
	info->unk_18 = ps->unk_FC;
	info->unk_1A = ps->unk_100;
	info->unk_1C = ps->unk_102;
	info->unk_1E = ps->unk_104;
	info->unk_20 = ps->unk_106;
	info->unk_22 = ps->unk_108;
	return 0;
}

/* the addresses IPCP is to ask for */
void AvepppSetDns( unsigned long my_ip, unsigned long his_ip, unsigned long my_dns1, unsigned long my_dns2,
	unsigned long his_dns1, unsigned long his_dns2 )
{
	PP_OS_CriticalLock();
	PP_ParamMyIp = my_ip;
	PP_ParamHisIp = his_ip;
	PP_ParamMyDns1 = my_dns1;
	PP_ParamMyDns2 = my_dns2;
	PP_ParamHisDns1 = his_dns1;
	PP_ParamHisDns2 = his_dns2;
	PP_OS_CriticalUnLock();
}

/* the addresses IPCP settled on */
void AvepppGetDns( unsigned long *my_ip, unsigned long *his_ip, unsigned long *my_dns1, unsigned long *my_dns2,
	unsigned long *his_dns1, unsigned long *his_dns2 )
{
	PPP_STR *ps;
	PPP_FSM *fsm;
	PPP_IPCP *ipcp;

	ps = &PP_ppp_str;
	fsm = &ps->ipcp;
	ipcp = fsm->addr;
	PP_OS_CriticalLock();
	*my_ip = ipcp->my_ip;
	*his_ip = ipcp->his_ip;
	*my_dns1 = ipcp->my_dns1;
	*my_dns2 = ipcp->my_dns2;
	*his_dns1 = ipcp->his_dns1;
	*his_dns2 = ipcp->his_dns2;
	PP_OS_CriticalUnLock();
}
