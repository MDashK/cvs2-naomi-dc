/* tcp_que: the ring of five received frames that the packet driver fills and the stack's task empties. */

#define TCP_QUE_MAX	5

typedef struct {
	long used;			/* 1 while it holds a frame */
	long len;
	long ifnum;			/* the interface it came in on */
	char data[0x600];
} TCP_QUE_ENT;

typedef struct {
	long unk_00;
	unsigned long wp;
	unsigned long rp;
	TCP_QUE_ENT ent[TCP_QUE_MAX];
} TCP_QUE;

TCP_QUE tcp_que_tbl;

void tcp_que_init( TCP_QUE *q )
{
	TCP_QUE_ENT *e ;
	long i ;

	q->wp = 0 ;
	q->rp = 0 ;
	for( i = 0 ; i < TCP_QUE_MAX ; i++ ){
		e = &q->ent[i] ;
		e->used = 0 ;
		e->len = -1 ;
		e->ifnum = 0 ;
	}
}

void tcp_que_regist( TCP_QUE *q, long ifnum, long len )
{
	long i ;

	i = q->wp % TCP_QUE_MAX ;
	q->ent[i].used = 1 ;
	q->ent[i].len = len ;
	q->ent[i].ifnum = ifnum ;
	q->wp++ ;
}

void tcp_que_release( TCP_QUE *q )
{
	long i ;

	i = q->rp % TCP_QUE_MAX ;
	q->ent[i].used = 0 ;
	q->ent[i].len = -1 ;
	q->ent[i].ifnum = 0 ;
	q->rp++ ;
}

long tcp_que_available( TCP_QUE *q )
{
	if( q->rp % TCP_QUE_MAX == ( q->wp + 1 ) % TCP_QUE_MAX )
		return 0 ;
	return 1 ;
}

long tcp_que_empty( TCP_QUE *q )
{
	if( q->rp % TCP_QUE_MAX == q->wp % TCP_QUE_MAX )
		return 1 ;
	return 0 ;
}

TCP_QUE_ENT *tcp_que_wptr( TCP_QUE *q )
{
	return &q->ent[q->wp % TCP_QUE_MAX] ;
}

TCP_QUE_ENT *tcp_que_rptr( TCP_QUE *q )
{
	return &q->ent[q->rp % TCP_QUE_MAX] ;
}
