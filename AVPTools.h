#if !defined(_AVPTOOLS_H_)
#define _AVPTOOLS_H_

inline char* findAVP(char* mem, unsigned short int avp_code, char* avp_value);

inline void initAVP(char* mem, int length)
{
	unsigned short int *totLength;
	unsigned char *totCount;
	char *point = mem;
	memset(point, 0x00, length);

	totLength = (unsigned short int*)(point + 2);

	*point = 0;		// protocol
	*(point+1) = 0; 	// count
	*totLength = 4;

	return;
}

inline int getLengthAVP(char* mem)
{
	unsigned short int *totLength;

	totLength = (unsigned short int*)(mem + 2);

	return *totLength;
}

inline bool isEmptyAVP(char* mem)
{
	if(*(mem+1) == 0) return true; 	// count

	return false;
}


inline void addAVP(char* mem, unsigned short int avp_code, char* avp_value)
{
	char* point = mem;
	int nValueLen;
	unsigned short int *totLength;
	unsigned char *totCount;
	char tempValue[128];
	char *tempP;

	totCount = (unsigned char*)(point+1);
	totLength = (unsigned short int*)(point+2);

	nValueLen = strlen(avp_value);

	// extend data area when find old data
	tempP = findAVP(mem, avp_code, tempValue);
	if(tempP != 0x00)
	{
		unsigned char *sub_length;
		char *sub_value;

		sub_length = (unsigned char *)(tempP + 2);
		sub_value = tempP + 4;

		// empty value is delete avp
		if(nValueLen == 0) {
			char *tmp = (char*)malloc(2048);
			int len = *totLength - (tempP - mem) - *sub_length;
			memcpy(tmp, tempP + *sub_length, len); // 뒷부분 백업
			memcpy(tempP, tmp, len); // 데이터복사
			free(tmp);

			*totLength -= (*sub_length); // 전체길이 수정
			return;
		}


		if(nValueLen < ((*sub_length)-4)) {
			memcpy(sub_value, avp_value, nValueLen); // 데이터복사
			memcpy(sub_value + nValueLen, sub_value + (*sub_length-4), *totLength - (tempP - mem) - *sub_length);
			// 뒷부분 복사

			*totLength -= ((*sub_length-4) - nValueLen); // 전체길이 수정
			*sub_length = (nValueLen+4); // 길이 변경
		} else if(nValueLen == (*sub_length-4)) {
			memcpy(sub_value, avp_value, nValueLen); // 데이터복사
		} else {
			char *tmp = (char*)malloc(2048);
			int len = *totLength - (tempP - mem) - *sub_length;
			memcpy(tmp, tempP + *sub_length, len); // 뒷부분 백업
			//memcpy(tmp, sub_value + (*sub_length-4), len); // 뒷부분 백업
			memcpy(sub_value, avp_value, nValueLen); // 데이터복사
			memcpy(sub_value + nValueLen, tmp, len); // 뒷부분 복사
			free(tmp);

			*totLength += (nValueLen - (*sub_length-4)); // 전체길이 수정
			*sub_length = (nValueLen+4); // 길이 변경
		}

		//printf("total2=%d\n", *totLength);
		return;
	}

	// empty value is delete avp
	if(nValueLen == 0) {
		return;
	}

	point += *totLength;

	memcpy(point, &avp_code, 2); point += 2; // code(2)
	*point = (nValueLen + 4);  point++;	// length(1)
	*point = 0x00;  point++;	// reserv(1)
	memcpy(point, avp_value, nValueLen); point += nValueLen;

	*totCount += 1;
	*totLength += (nValueLen + 4);

	//printf("total=%d\n", *totLength);

	return;
}

inline void addAVP2(char* mem, unsigned short int avp_code, char* avp_value)
{
	char* point = mem;
	int nValueLen;
	unsigned short int *totLength;
	unsigned char *totCount;
	char tempValue[128];
	char *tempP;


	totCount = (unsigned char*)(point+1);
	totLength = (unsigned short int*)(point+2);

	nValueLen = strlen(avp_value);

	point += *totLength;

	memcpy(point, &avp_code, 2); point += 2; // code(2)
	*point = (nValueLen + 4);  point++;	// length(1)
	*point = 0x00;  point++;	// reserv(1)
	memcpy(point, avp_value, nValueLen); point += nValueLen;

	*totCount += 1;
	*totLength += (nValueLen + 4);

	return;
}


inline char* findAVP(char* mem, unsigned short int avp_code, char* avp_value)
{
	char* point = mem;
	int nValueLen;
	unsigned short int *totLength;
	unsigned char *totCount;
	unsigned short int *code;
	unsigned char *length;
	char *value;
	int idx;

	*avp_value = 0x00;

	totCount = (unsigned char*)(point+1);
	totLength = (unsigned short int*)(point+2);

	point += 4;

	for(idx = 0; idx < *totCount; idx++)
	{
		code = (unsigned short int*)point;
		length = (unsigned char *)(point + 2);
		value = point + 4;

		if(*code == avp_code) {
			memcpy(avp_value, value, (*length)-4);
			avp_value[(*length)-4] = 0x00;
			break;
		}

		point += (*length);
	}

	if(idx == *totCount) return 0x00;

	return point;
}

inline char* nextAVP(char* mem, char* pos, unsigned short int &avp_code, char* avp_value)
{
	char* point = mem;
	int nValueLen;
	unsigned short int *totLength;
	unsigned char *totCount;
	unsigned short int *code;
	unsigned char *length;
	char *value;

	*avp_value = 0x00;

	totCount = (unsigned char*)(mem+1);
	totLength = (unsigned short int*) (mem+2);

	if(*totLength <= (pos-mem)) return 0x00;

	point = pos;

	code = (unsigned short int*)point;
	length = (unsigned char *)(point + 2);

	point += (*length); // next skip

	//printf("total2=%d,%d\n", *totLength, pos-mem);
	if(*totLength <= (point-mem)) return 0x00;

	code = (unsigned short int*)point;
	length = (unsigned char *)(point + 2);
	value = point + 4;

	avp_code = *code;
	memcpy(avp_value, value, (*length)-4);
	avp_value[(*length)-4] = 0x00;

//	point += (*length);

	return point;
}

#endif
