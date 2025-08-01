#ifndef __PLUGIND_PARSER_HEADER__
#define __PLUGIND_PARSER_HEADER__

#include <map>
#include <string>

using namespace std;


#define	MAX_TOK_SIZE	1024
#define	TOK_EOS			-1
#define	TOK_ID			-10
#define	TOK_VAL			-11
#define	TOK_ERR			-255


class CMdParser {
public:
    CMdParser(char *);
    ~CMdParser();

    int		isDecoded;
    string	protocol, opcode, host, source, port;
    int 	decode();
    string	getValue(string k);

protected:
	int		get_token();

private:
	int		tok_i;
	char	*buf;
	char	tok[MAX_TOK_SIZE];

    map<string, string> parmap;
};


#endif
