// SSL 
#include <openssl/ssl.h>
#include <errno.h>
#include <sys/types.h>

// Socket
#ifdef _WIN32 
#include <winsock2.h>
#elif __GNUC__ 
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netdb.h>
#endif 
#include <fcntl.h>
#include <signal.h>
#include <string.h>

#define HOST		"17.149.34.140:2195"
#define KEYFILE		"certificate/ktcert.pem"
#define CALIST		"certificate/ca.pem"
#define PASSWORD	"pass00"

#define TOKEN_LENGTH 	32
#define MAX_PAYLOAD	1024

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5


unsigned char msg[]= "{\"aps\" : { \"alert\" : \"Calling\" , \"badge\" : 1 , \"sound\" : \"test.caf\" }, \"action\" : \"sendcid\",\"cid\" : \"%s\",\"channelid\" : \"%d\",\"boardid\" : \"%d\",\"asid\" : \"%d\"}";

unsigned char endmsg[]= "{\"aps\" : { \"alert\" : \"End Call\" , \"badge\" : 1 , \"sound\" : \"test.caf\" }, \"action\" : \"endcall\",\"cid\" : \"%s\"}";

#if 0
char* temp_cid = {"01066676194"};
int channel = 1234;
int board = 0;
int as = 0;
#endif

unsigned char sendBuffer[1024];

//unsigned char msg[]="{\"aps\" : { \"alert\" : \"Calling\" , \"badge\" : 1 , \"sound\" : \"test.caf\" }, \"action\" : \"sendcid\",\"cid\" : \"01020316360\",\"channelid\" : \"1234\",\"boardid\" : \"0\",\"asid\" : \"0\"}";

//unsigned char msg[]="{\"aps\" : { \"alert\" : \"Calling\" , \"badge\" : 1 , \"sound\" : \"test.caf\" }, \"action\" : \"endcall\",\"cid\" : \"01020316360\"}";

unsigned char token[32];

#if 0
char temp_token[32]={
        0x89,0x8e,0x64,0xb7,0xc8,0x84,0x78,0xd1,
        0x97,0x86,0x5b,0x66,0x18,0xc8,0xf3,0x2d,
        0x14,0x18,0x33,0x71,0x24,0x54,0x23,0x75,
        0xcc,0xbd,0x46,0xaa,0xc9,0xc3,0x7a,0x58,
};
#endif

char t_token[180]={
	"137,142,100,183,200,132,120,209,151,134,91,102,24,200,243,45,20,24,51,113,36,84,35,117,204,189,70,170,201,195,122,88,"
};

extern void logprintf(char nDebugLevel, char *fmt, ...);

static int password_cb(char *buf,int num,int rwflag,void *userdata);

#ifdef _WIN32 
#pragma pack(1)
#endif 
typedef struct {
	unsigned char cmd;
	unsigned short token_length;
	unsigned char token[TOKEN_LENGTH];
	unsigned short payload_length;
	unsigned char payload[MAX_PAYLOAD];
	// 여기서부터는 편의를 위한 정보
	unsigned int activeLength;
} 
#ifdef __GNUC__ 
__attribute__((__packed__))
#endif
PACKET;

char* getItem(char* data, char split, char *retV)
{
    while(*data != 0x00 && *data != split && *data != '\n' && *data != '\r') {
        if( *data == ' ' ) { data++; continue; }
        *retV++ = *data++;
    }
    *retV = 0x00;

    if(*data == '\r') data ++;

    return (*data == 0x00)? data : data+1;
}

void create_token(unsigned char* token, char* temp_token)
{
	int i;
	char *pIndex, *nextIndex;
	char data[10];
	
	logprintf(DEBUG_LEVEL3, "create token start\n");
//	logprintf(DEBUG_LEVEL3, "temp_token = [%s]\n", temp_token);
	
	pIndex = temp_token;	

	for(i=0; i<32; i++)
	{
		memset(data, 0x00, sizeof(data));
		pIndex = getItem(pIndex, ',', data);
		token[i] = atoi(data);
//		logprintf(DEBUG_LEVEL3, "temp[%d] = %d\n", i, token[i]);
	}
}

#if 0
int main (int argc, char * const argv[]) 
{
//	send_iphone_msg(1, temp_cid, channel, board, as);
	send_iphone_msg(1, temp_cid, channel, board, as);
	return 0;
}
#endif

int send_iphone_msg(int type, char* temp_cid, int channelid, int boardid, int asid, char* temp_token, int cause)
{

	char cid[12];
	strcpy(cid, temp_cid);

	BIO *sbio;
	SSL * ssl;
	SSL_CTX * ctx;
	PACKET toSend;
	int ret;
	int n;
	
	// OpenSSL 초기화
	SSL_load_error_strings();
	ERR_load_BIO_strings();
	OpenSSL_add_all_algorithms();
#ifdef SSLeay_add_all_algorithms
	SSLeay_add_all_algorithms();
	SSLeay_add_ssl_algorithms();
#endif 	
	// SSL 컨텍스트 생성
	ctx = SSL_CTX_new(SSLv23_client_method());
	if(ctx == NULL)
	{
		logprintf(DEBUG_LEVEL3, "Failed to create context\n");
		return 1;
	}

	// 푸쉬서버에게 보낼 클라이언트 인증서를 로드함
    	if(!(SSL_CTX_use_certificate_chain_file(ctx,KEYFILE))) {
		SSL_CTX_free(ctx);
		logprintf(DEBUG_LEVEL3, "Can't load certificate chain file\n");
		return 1;
	}

	SSL_CTX_set_default_passwd_cb(ctx,password_cb);	
	if(!(SSL_CTX_use_PrivateKey_file(ctx,KEYFILE,SSL_FILETYPE_PEM))) 
	{
		SSL_CTX_free(ctx);
		logprintf(DEBUG_LEVEL3, "Failed to set to use private key file\n");
		return 2;
	}

	//서버 인증서를 검사할 CA 목록	
	if(!(SSL_CTX_load_verify_locations(ctx,CALIST,0))) {
		logprintf(DEBUG_LEVEL3, "Failed to locate CA list\n");
	}
	
	sbio = BIO_new_ssl_connect(ctx);
	BIO_get_ssl(sbio, &ssl);
	SSL_set_mode(ssl, SSL_MODE_AUTO_RETRY);
	BIO_set_conn_hostname(sbio, HOST);

	// 푸쉬서버로 연결
	if(BIO_do_connect(sbio) <= 0)
	{
		logprintf(DEBUG_LEVEL3, "failed to connect\n");
		SSL_CTX_free(ctx);
		return 4;
	}
		
	// 연결 결과 확인
	ret = SSL_get_verify_result(ssl);
	if(ret!=X509_V_OK) {
		logprintf(DEBUG_LEVEL3, "Failed to verify. (%d)\n",ret);
	}
	
	if(type==1)
		sprintf((char*)sendBuffer, (char*)msg, cid, channelid, boardid, asid);
	else
		sprintf((char*)sendBuffer, (char*)endmsg, cid, cause);
	logprintf(DEBUG_LEVEL3, "sendbuffer = [%s]\n", sendBuffer);

	create_token(token, temp_token);


	// 보낼 메세지 구성
	toSend.cmd = 0;
	toSend.token_length = TOKEN_LENGTH;
	memcpy(toSend.token,token,TOKEN_LENGTH);
	toSend.payload_length = strlen((char*)sendBuffer);
	memcpy(toSend.payload, sendBuffer, toSend.payload_length);
	toSend.activeLength = toSend.token_length + toSend.payload_length + 5;
	
	// 엔디언 변환
	toSend.token_length = htons(toSend.token_length);
	toSend.payload_length = htons(toSend.payload_length);
	{
		int nWrite = BIO_write(sbio,&toSend,toSend.activeLength);
		if (nWrite != toSend.activeLength) {
			logprintf(DEBUG_LEVEL3, "Failed to send packet.\n");
			SSL_CTX_free(ctx);
			return -1;
		} else {
			logprintf(DEBUG_LEVEL3, "Packet have been sent successfully!\n");
			SSL_CTX_free(ctx);
			return 0;
		}
	}
}

static int password_cb(char *buf,int num,int rwflag,void *userdata)
{
	static char* passwd = PASSWORD;
	if(num<(int)strlen(passwd)+1)
		return 0;
	
	strcpy(buf,passwd);
	return(strlen(passwd));
}
