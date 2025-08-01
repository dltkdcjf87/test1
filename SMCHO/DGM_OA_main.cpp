/* File Header
 *fsh**************************************************************
 ******************************************************************
 **
 **  FILE : DGM_OA_main.cpp
 **
 ******************************************************************
 ******************************************************************
 BLOCK          : 
 SUBSYSTEM      : 
 SOR-NAME       : 
 VERSION        : V?.0
 DATE           : 2011/09/14
 AUTHOR         : SEUNG-MO, CHO
 HISTORY        : 
 PROCESS(TASK)  :
 PROCEDURES     : 
 DESCRIPTION    : Home Centrex Open API
 REMARKS        : 
 *end*************************************************************/


#include "DGM_main.h"
#include "DGM_OA_main.h"


extern  void *receive_oapi(void *arg);


char    mbody[1024];
char    content_length[32];


int             nSession;
OAPI_SESSION	Session[MAX_OAPI_SESSION];


// string in Request URI from OP(Open Platform)
// ex) GET /setc2c HTTP/1.1
const char *SET_C2C  = "/call/clicktocall";
const char *GET_C2C  = "/call/clicktocalltime";

const char *SET_CID  = "/cid/cidsetnoti";
const char *RST_CID  = "/cid/cidunsetnoti";
const char *GET_CID  = "/cid/getnotiinfo";

const char *SET_CFA  = "/call/setcallforwarding";
const char *RST_CFA  = "/call/unsetcallforwarding";
const char *GET_CFA  = "/call/callforwardinginfo";

const char *SET_DND  = "/call/setoutgoingvoicemessage";
const char *RST_DND  = "/call/unsetoutgoingvoicemessage";
const char *GET_DND  = "/call/outgoingvoicemessageinfo";

const char *SET_XTA  = "/call/realtimecallforwarding";
const char *SET_RPU  = "/call/realtimecallpickup";
const char *SEND_SMS = "/sms/sendsms";

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : findCRLF
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : ptr
 * DESCRIPTION    : return next(after CRLF) string point
 * REMARKS        : 
 **end*******************************************************/
char *findCRLF(char *str)
{
    for(int i = 0; i < strlen(str); i ++)
    {
        if((str[i] == ASCII_CR) && (str[i+1] == ASCII_LF))
        {
            if(i >= strlen(str)-2)      // Last CRLF
            {
                str[i] = '\0';
                return(NULL);
            }
            
            str[i]   = '\0';
            str[i+1] = '\0';
            return(&str[i+2]);
        }
    }
    return (NULL);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : get_request_info
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : length (0 = error or not found)
 * DESCRIPTION    : get content length
 * REMARKS        : 
 **end*******************************************************/
int get_request_info(sFIELD *field)
{
    STRs    param;
    char    *str;
    
    for(int i = 0; i < field->cnt; i ++)
    {
        if(strncasecmp(field->str[i], "Content-Length", 13) == 0)
        {
            str = (char *)malloc(strlen(field->str[i])+1);
            strcpy(str, field->str[i]);
            str[strlen(field->str[i])] = '\0';
            
            bzero(&param, sizeof(STRs));
            split_string(str, ':', &param);
            free(str);
            
            if(param.cnt != 2)
            {
                logout(LOG_LV3 "[ERROR] Content-Length format[%s][%d]\n", field->str[i], param.cnt);
                field->session->result_code = CODE_400_BAD_REQUEST;
                return (FALSE);
            }
            
            delete_white_space(param.str[1]);
            logout(LOG_LV3 "=====> param[1] = %s\n", param.str[1]);
            field->content_length = strtol(param.str[1], (char **)NULL, 10);
        }
        else if(strncasecmp(field->str[i], "Host", 4) == 0)
        {
            str = (char *)malloc(strlen(field->str[i])+1);
            strcpy(str, field->str[i]);
            str[strlen(field->str[i])] = '\0';
            
            bzero(&param, sizeof(STRs));
            split_string(str, ':', &param);
            free(str);
            
            if((param.cnt != 2) && (param.cnt != 3))    // Host: IP:PORT
            {
                logout(LOG_LV3 "[ERROR] Host format[%s]\n", field->str[i]);
                field->session->result_code = CODE_400_BAD_REQUEST;
                return (FALSE);
            }
            strncpy(field->host, param.str[1], MAX_FIELD_LEN);
        }

    }

    return(TRUE);
}


#define CMP_URI(a)  strcasecmp(field->request_uri, a)

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : URItoAPI
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : 
 * REMARKS        : Request-URI: "/URI" or "/URI?prameter=value&parameter=value..."
 **end*******************************************************/
int URItoAPI(sFIELD *field)
{
    STRs    param;
    
    if(field->method == METHOD_GET)
    {
        split_string(field->request_uri, '?', &param);
    
        if(param.cnt != 2)      // GET.. if no parameters then request error
        {
            logout(LOG_ERR "OAPI::URI Splite Error[cnt(%d) > 1]\n", param.cnt);
            field->session->result_code = CODE_400_BAD_REQUEST;
            return(FALSE);
        }
        
        strcpy(field->request_uri, param.str[0]);
        
        field->body = (char *)malloc(strlen(param.str[1])+1);
        strcpy(field->body, param.str[1]);
        field->body[strlen(param.str[1])] = '\0';
    }
    
    if     (CMP_URI(SET_C2C) == 0) { field->ruri = RURI_SET_C2C; }
    else if(CMP_URI(GET_C2C) == 0) { field->ruri = RURI_GET_C2C; }
    
    else if(CMP_URI(SET_CID) == 0) { field->ruri = RURI_SET_CID; }
    else if(CMP_URI(RST_CID) == 0) { field->ruri = RURI_RST_CID; }
    else if(CMP_URI(GET_CID) == 0) { field->ruri = RURI_GET_CID; }
    
    else if(CMP_URI(SET_CFA) == 0) { field->ruri = RURI_SET_CFA; }
    else if(CMP_URI(RST_CFA) == 0) { field->ruri = RURI_RST_CFA; }
    else if(CMP_URI(GET_CFA) == 0) { field->ruri = RURI_GET_CFA; }
    
    else if(CMP_URI(SET_DND) == 0) { field->ruri = RURI_SET_DND; }
    else if(CMP_URI(RST_DND) == 0) { field->ruri = RURI_RST_DND; }
    else if(CMP_URI(GET_DND) == 0) { field->ruri = RURI_GET_DND; }
    
    else if(CMP_URI(SET_XTA) == 0) { field->ruri = RURI_SET_CTX; }
    else if(CMP_URI(SET_RPU) == 0) { field->ruri = RURI_SET_RPU; }
    else if(CMP_URI(SEND_SMS)== 0) { field->ruri = RURI_SEND_SMS;}
    else
    {
        logout(LOG_ERR "OAPI::UNDEF Request-URI [%s]\n", field->request_uri);
        field->session->result_code = CODE_404_NOT_FOUND;
        return (FALSE);
    }

    logout(LOG_LV3 "OAPI::ruri = %d\n", field->ruri);
    return(TRUE);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : check_request_line
 * CLASS-NAME     : 
 * PARAMETER      : IN(request line string)
 * RET. VALUE     : BOOL
 * DESCRIPTION    : check request line format
 * REMARKS        : format = Mehod SP Request-URI SP HTTP-Version CRLF
 **end*******************************************************/
int check_request_line(sFIELD *field)
{
	STRs	param;

    split_const_string(field->str[0], ASCII_SP, &param);
    
	if(param.cnt != 3)
	{
        logout(LOG_LV1 "Request Line Param Count Error[%d] != 3\n", param.cnt);

        field->session->result_code = CODE_400_BAD_REQUEST;
		return (FALSE);
	}
    
    // check Method
	if(strcasecmp(param.str[0], "GET") == 0)
    {
        field->method = METHOD_GET;
    }
    else if(strcasecmp(param.str[0], "POST") == 0)
    {
        field->method = METHOD_POST;
    }
    else
    {
        logout(LOG_LV1 "Method Error = %s\n", param.str[0]);
        field->session->result_code = CODE_400_BAD_REQUEST;
        return(FALSE);     
    }
    
    // check Request-URI
    strncpy(field->request_uri, param.str[1], MAX_FIELD_LEN);
    
    if(URItoAPI(field) == FALSE) { return(FALSE); }
    
    // check HTTP version ?? nothing to Do....
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_Message
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : 
 * DESCRIPTION    : Parsing Receive Message(URL & Body)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_Message(int len, char *str, sFIELD *field)
{
    char    *ptr;
    
    for(int i = 0; i < MAX_FIELD_COUNT; i++)
    {
        // str = current string pointer
        // ptr = next string pointer
        // ex) abcdCRLFefghi
        //     ^str    ^ptr
        if((ptr = findCRLF(str)) != 0)      
        {
            strncpy(field->str[i], str, MAX_FIELD_LEN);
            field->cnt++;
            str = ptr;
            
            if(strlen(str) <= 2) { break; }     // Last CRLF & No Body
            
            // header field+CRLF+....+field+CRLF+CRLF+CRLF+body....
            if((str[0] == ASCII_CR) && (str[1] == ASCII_LF))    // BODY
            {
                str += 2;       // skip CR+LF
#ifdef SELF_TEST
                // skil "body=".... test web script include "body="... made by Hojung
                if(strncmp(str, "body=", 5) == 0) { str += 5; }
#endif         
                change_escape_to_ascii(str);        // delete %20, %3A/....
//                delete_question_and_space(str);

                field->body = (char *)malloc(strlen(str)+1);
                strcpy(field->body, str);
                field->body[strlen(str)] = '\0';
                break;
            }
            continue;
        }
        break;
    }

    // check request line : GET or POST
    // if receive message was truncated... (size so big....)
    // the first line is not request line
    if(check_request_line(field) == FALSE)  { return(FALSE); }
    if(get_request_info(field) == FALSE)    { return(FALSE); }
    
    if((field->method == METHOD_POST) && (field->content_length == 0))
    {
        logout(LOG_LV1 "[ERROR] POST don't have Body\n");
        field->session->result_code = CODE_400_BAD_REQUEST;
        return(FALSE);
    }

#ifdef DEBUG    
    logout(LOG_LV3 "\n\n");
    for(int j = 0; j < field->cnt; j++)
    {
        logout(LOG_LV3 "field->str[%02d] = %s\n", j, field->str[j]);	
    }
    
    logout(LOG_LV3 "field->host   = %s\n", field->host);
    logout(LOG_LV3 "field->method = %d\n", field->method);
    logout(LOG_LV3 "field->ruri   = %d\n", field->ruri);
    
    if(field->body)
        logout(LOG_LV3 "host->body[%d] = %s\n", field->content_length, field->body);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Do_OpenAPI_Service
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
int Do_OpenAPI_Service(int index, sFIELD *field)
{
    switch(field->ruri)
    {
        case RURI_SET_C2C: return(OA_SendSetC2CRQ_toSCM(index, field));
        case RURI_GET_C2C:             // FIXME             
            break;
            
        case RURI_SET_CID: return(OA_SendSetCIDRQ_toSCM(index, field));
        case RURI_GET_CID: return(OA_SendGetCIDRQ_toSCM(index, field));
        case RURI_RST_CID: return(OA_SendUnsetCIDRQ_toSCM(index, field));
    
        case RURI_SET_CFA: return(OA_SendSetCFARQ_toSCM(index, field));
        case RURI_GET_CFA: return(OA_SendGetCFARQ_toSCM(index, field));
        case RURI_RST_CFA: return(OA_SendUnsetCFARQ_toSCM(index, field));
            
        case RURI_SET_DND: return(OA_SendSetDNDRQ_toSCM(index, field));
        case RURI_GET_DND: return(OA_SendGetDNDRQ_toSCM(index, field));
        case RURI_RST_DND: return(OA_SendUnsetDNDRQ_toSCM(index, field));
            
        case RURI_SET_RPU: return(OA_SendSetRPURQ_toSCM(index, field));
            
        case RURI_SET_CTX: return(OA_SendSetCTXRQ_toSRM(index, field));     // Send to SRM...(get bd, ch form callid)
        case RURI_SEND_SMS:return(OA_SendSMSRQ_toISMC(index, field));
        default:
            Session[index].result_code = CODE_404_NOT_FOUND;
            
            return(FALSE);
    }
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_Message
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : 
 * DESCRIPTION    : Parsing Receive Message(URL & Body)
 * REMARKS        : 
 **end*******************************************************/
int Processing_Message(int index, int len, char *rdata)
{
    sFIELD  field;
    
    logout(LOG_LV3 "=========================================\n");
    logout(LOG_LV3 "Receive Data LEN = %d\n", len);
    logout(LOG_LV3 "\n%s\n\n", rdata);
    logout(LOG_LV3 "=========================================\n");
    
    bzero(&field, sizeof(sFIELD));
    field.session = &Session[index];
    
    // parsing: reveive packet => sFIELD...
	if(Parsing_Message(len, rdata, &field) == FALSE)
    { 
        logout(LOG_LV1 "[ERROR] OAPI::Parsing_Message() ErrCode = %d\n", field.session->result_code);
        OA_SendHttpError_OP(index);
        if(field.body != NULL) { free(field.body); }
        return (FALSE); 
    }
    
    if(Do_OpenAPI_Service(index, &field) == FALSE)
    { 
        logout(LOG_LV1 "[ERROR] OAPI::Do_OpenAPI_Service() ErrCode = %d\n", field.session->result_code);
        OA_SendHttpError_OP(index); 
        if(field.body != NULL) { free(field.body); }
        return (FALSE); 
    }
    
    if(field.body != NULL) { free(field.body); }
    return(TRUE);

}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : read_message_from_socket
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : NONE
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
void read_message_from_socket(int index)
{
	struct	timeval	Tout;
	fd_set	rmask;
	int		s, n, newfd;
	char	packet[MAX_OAPI_PACKET_LEN+1];

	newfd = Session[index].fd;

	while(1)
	{
		Tout.tv_sec  = 30;
		Tout.tv_usec = 0;

		FD_ZERO(&rmask);
		FD_SET(newfd, &rmask);
        
		if((s = select(newfd+1, &rmask, (fd_set *)0, (fd_set *)0, &Tout)) < 0)
		{
			logout(LOG_LV1 "select fail rc = %d\n", s);
			continue;
		}

		if(s == 0) { continue; }		// Time out: 30 SEC

		if(FD_ISSET(newfd, &rmask))
		{
            bzero(packet, MAX_OAPI_PACKET_LEN+1);
			if((n = read(newfd, (char *)packet, MAX_OAPI_PACKET_LEN)) <= 0)
			{
				if(errno == EINTR) continue;
#ifdef DEBUG
                if(n == 0)
                    logout(LOG_LV3 "[%d] FD = %d Connection Closed !!!\n", index, newfd);
                else
#endif
                    logout(LOG_LV3 "%s() read fail n = %d\n", __FUNCTION__, n);
				close(newfd);
				return;
			}
            
			Processing_Message(index, n, packet);
		}
	}
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : receive_oapi
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : NONE(0-sudo)
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
void *receive_oapi(void *arg)
{
	int		index;

	index = *((int *)arg);

	pthread_detach(pthread_self());

	read_message_from_socket(index);
    
    logout(LOG_LV3 "Session[%d]  Deleted fd = %d !!, nSeesion = %d\n", index, Session[index].fd, nSession-1);

	bzero(&Session[index], sizeof(OAPI_SESSION));	// clear Session Info

	nSession --;
    return(0);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OAPI_main
 * CLASS-NAME     : 
 * PARAMETER      : 
 * RET. VALUE     : NONE(LOOP)
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
int OAPI_main(void)
{
    int     sockfd, client, newfd;
	struct	sockaddr_in addr;
	char	buff[64];
    int     i;

	bzero(Session, sizeof(OAPI_SESSION) * MAX_OAPI_SESSION);
    
    if((sockfd = TCP_MakeServer(OAPI_PORT, 63)) < 0)
    {
        logout(LOG_ERR "OAPI::Make Server Error [%d, %d] \n", sockfd, errno);
        exit(0);
    }

	for(;;)
	{
		client = sizeof(addr);
		newfd  = accept(sockfd, (struct sockaddr *)&addr, (socklen_t *)&client);

		if(nSession >= MAX_OAPI_SESSION)
		{
			logout(LOG_ERR "OAPI Client Full\n");
			close(newfd);
			continue;
		}

		for( i = 0; i < MAX_OAPI_SESSION; i ++)
		{
			if(Session[i].fd == 0)
			{
				Session[i].fd   = newfd;
				Session[i].time = time(NULL);
				Session[i].type = CLIENT_TYPE_OAPI;
				break;
			}
		}

		if(i > MAX_OAPI_SESSION)
		{
			logout(LOG_ERR "OAPI::Client Full, check client Table\n");
			close(newfd);
			continue;
		}

		logout(LOG_LV3 "[%d] New OAPI Clients : FD = %d From %s:%d, nSession = %d\n", i, newfd, inet_ntop(AF_INET, &addr.sin_addr, buff, sizeof(buff)), ntohs(addr.sin_port), nSession+1);

		nSession ++;
		pthread_create(&Session[i].tid, NULL, receive_oapi, (void *)&i);
	}
    
    return (TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OAPI_MainThread
 * CLASS-NAME     : 
 * PARAMETER      : 
 * RET. VALUE     : NONE(LOOP)
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
void *OAPI_MainThread(void *arg)
{
	pthread_detach(pthread_self());
    
	OAPI_main();

    pthread_exit((void*)-1);
}
