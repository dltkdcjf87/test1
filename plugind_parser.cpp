#include <string.h>
#include <stdio.h>
#include <ctype.h>

#include "plugind_parser.h"


CMdParser::CMdParser(char *m)
{
    buf = m;
    tok[0] = 0;
    tok_i = 0;

    isDecoded = 0;
}


CMdParser::~CMdParser()
{
}


int CMdParser::get_token()
{
    int		state = 0;
    int		quotechar;

    // NULL for end of string
    if (*buf == 0) return TOK_EOS;

    // setup first string
    tok_i = 0;	// index
    state = 0;

    while (*buf)
    {
		if (state == 0) 
		{
		    if (isalnum(*buf) || *buf == '_') 
		    {
				// '_' is also considered as alphabet
				// TODO: also accept '%' escape sequence
				state = 1;
				tok[tok_i] = *buf;
				tok_i++;
				buf++;
	    	} 
	    	else 
	    	{
				switch (*buf) 
				{
				case '%':
				    // escape sequence
//		    		if ( debugflag > 5 )
//						printf( "error tokenizing[%c]\n", *buf );
				    return TOK_ERR;
				case '&':
				case '?':
				case '=':
				case ':':
				case '.':
				case '/':
				case ';':
				case '\n':
				    tok[tok_i] = *buf;
				    tok_i++;
				    buf++;
				    // terminate string
				    tok[tok_i] = '\0';
				    // normal token
//				    if ( debugflag > 5 )
//						printf( "token[%s]\n", tok );
				    return tok[0];
				case '\'':
				case '\"':
				    quotechar = *buf;
				    tok[tok_i] = *buf;	// include the quote
				    tok_i++;
				    buf++;
				    while (*buf) 
				    {
						if ( *buf == quotechar ) 
						{
						    tok[tok_i] = *buf;
						    tok_i++;
			    			return TOK_VAL;
						}
		    		}
				    // error : quote not closed
//				    if ( debugflag > 5 )
//						printf( "error : quote not closed[%c]\n", quotechar );
				default:
//				    if ( debugflag > 5 )
//						printf( "error tokenizing[%c]\n", *buf );
				    return TOK_ERR;
				}
	    	}
		} 
		else 
		{
		    // state == 1;
		    // only accept alphanumeric
		    // TODO: also accept '%' escape sequence
		    if (!(isalnum(*buf) || *buf == '_')) 
		    {
				// stop 
				// terminate string
				tok[tok_i] = '\0';
//				if ( debugflag > 5 )
//				    printf( "token id[%s]\n", tok );
				return TOK_ID;
		    }
		    tok[tok_i] = *buf;
		    tok_i++;
	    	buf++;
		}
    }

    // end of string
    if ( state == 0 ) 
    {
		// no string end of string
//		if ( debugflag > 5 )
//	    	printf( "token eos index=[%d]\n", tok_i );
		return TOK_EOS;
    } 
    else 
    {
		// return ID
		tok[tok_i] = '\0';
//		if ( debugflag > 5 )
//	    	printf( "token id[%s]\n", tok );
		return TOK_ID;
    }
}


int CMdParser::decode()
{
    int		token;
    string	id, value;

	
    //
    // reset decode status
    //
    isDecoded = 0;

    //
    // get protocol
    //
    if ( (token = get_token()) != TOK_ID ) 	// plugin
    {
		// error
		return -1;
    }
    protocol = tok;

    // match '://'
    if ( get_token() != ':' ) 
    {
		// ':' expected
		return -1;
    }
    if ( get_token() != '/' ) 
    {
		// '/' expected
		return -1;
    }
    if ( get_token() != '/' ) 
    {
		// '/' expected
		return -1;
    }


    // get host
    if ( (token = get_token()) != TOK_ID ) 
    {
		// error
		return -1;
    }
    host = tok;


    // get source
    // [optional] get port
    token = get_token();
    if ( token == '.' ) 
    {
		// next token should be TOK_ID
		token = get_token();
		if ( token != TOK_ID ) 
		{
		    // 'source expected'
		    return -1;
		}
		source = tok;

		// read next token
		token = get_token();
    }
    if ( token == ':' ) 
    {
		// get port
		token = get_token();
		if ( token != TOK_ID ) 
		{
		    // 'port expected'
		    return -1;
		}
		port = tok;

		// read next token
		token = get_token();
    }


    // [optional] get opcode
    opcode = "";
    while ( token == '/' ) 
    {
		token = get_token();
		if ( token != TOK_ID ) 
		{
		    // id expected
		    return -1;
		}

		if ( opcode.empty() ) 
		{
		    // discard first '/'
		    opcode = tok;
		} 
		else 
		{
		    opcode = opcode + "/" + tok;
		}

		token = get_token();
    }


    // [optional] get parameter
    if ( token != '?' ) 
    {
		// discard rest
		isDecoded = 1;
		return 0;
    }
    
    token = get_token();
    while ( token != TOK_EOS ) 
    {
		// ID '=' VALUE
		if ( token == TOK_ID ) 
		{
		    // this is the parameter name
		    id = tok;
		} 
		else if ( token == '&' ) 
		{
		    // clear and continue with next parameter
		    token = get_token();
//		    cout << "& => continueing" << endl;
		    continue;
		} 
		else 
		{
		    // should be error => discard until '&' or EOS appears
		    do 
		    {
				token = get_token();
	    	} while ( (token != TOK_EOS) && (token != '&') );
		    if ( token == TOK_EOS ) 
		    {
				isDecoded = 1;
				return 0;
	    	}

		    token = get_token();
		    continue;
		}

		token = get_token();
		if ( token != '=' ) 
		{
		    // should be error => discard until '&' or EOS appears
		    do 
		    {
				token = get_token();
	    	} while ( (token != TOK_EOS) && (token != '&') );
	    	if ( token == TOK_EOS ) 
	    	{
				isDecoded = 1;
				return 0;
	    	}

		    token = get_token();
		    continue;
		}

		token = get_token();
		if ( token == TOK_ID || token == TOK_VAL ) 
		{
		    // this should be 'value'
		    value = tok;
	    	parmap[id] = value;
//	    	cout << "map [" << id << "] = [" << value << "]" << endl;
		} 
		else if ( token == '&' ) 
		{
		    // clear and continue with next
		    token = get_token();
	    	continue;
		} 
		else 
		{
		    // should be error => discard until '&' or EOS appears
		    do 
		    {
				token = get_token();
	    	} while ( (token != TOK_EOS) && (token != '&') );
	    	if ( token == TOK_EOS ) {
				isDecoded = 1;
				return 0;
	    	}

		    token = get_token();
		    continue;
		}

		// get next token
		token = get_token();
    }

    isDecoded = 1;
    return 0;
}

string CMdParser::getValue( string k )
{
    return parmap[k];
}
