#include "CIriHelper_N3.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static size_t normascii(FILE* f, unsigned char x);
static size_t normmulti(FILE* f, const char* str);
static size_t normescaped(FILE* f, const char* str);
static void asunicodeescaped(FILE* f, uint16_t val);
static size_t evaluate_buflen(const char* str, size_t l);

static bool represent_in_utf8(uint16_t val);
static void print_as_utf8(FILE* f, uint16_t val);
static void print_character(FILE* f, uint32_t val);


void fprintf_as_n3(FILE* f, const char* str, size_t l){
	if(f == NULL || str == NULL) return;

	const char* extraprint;
	for(size_t i=0; i<l; i++){
		if(str[i] == '\\'){
			i += normescaped(f, &str[i]);
		} else if(str[i] & 1<<7){
			i += normmulti(f, &str[i]);
		} else {
			normascii(f, str[i]);
		}
	}
}

static size_t normescaped(FILE* f, const char* str){
	unsigned long int val;
	char tmp[9] = {0,0,0,0,0,0,0,0,0};
	char* endptr;
	switch(str[1]){
		case 'u':
			memcpy(tmp, str+2, 4);
			val = strtoul(tmp, &endptr, 16);
			print_character(f, val);
			return 5;
		case 'U':
			memcpy(tmp, str+2, 8);
			val = strtoul(tmp, &endptr, 16);
			print_character(f, val);
			return 9;
		case '\'':
		case '\"':
		case 'n':
		case 'r':
		case 't':
			fputc('\\', f);
			fputc(str[1], f);
			return 1;
		case '\\':
			fputc('\\', f);
			fputc('\\', f);
			return 1;
		default:
			fputc('\\', f);
			fputc('\\', f);
			return 0;
	}
}

char* normalize_as_n3(const char* str, size_t l){
	if(str == NULL) return NULL;
	FILE* f;
	char* buf;
	//size_t bufsize = evaluate_buflen(str, l);
	//buf = malloc(bufsize+1);
	//f = fmemopen(buf, bufsize, "wb");
	size_t bufsize = 0;
	f = open_memstream(&buf, &bufsize);
	fprintf_as_n3(f, str, l);
	fputc('\0', f);
	fclose(f);
	return buf;
}



static size_t evaluate_buflen(const char* str, size_t l){
	size_t bufsize = l;
	for(size_t i=0; i<l; i++){
		if(str[i] & 1<<7){
			bufsize += 6;
			continue;
		} if(str[i] >= 0x7F) {
			bufsize += 5;
		}
		switch(str[i]){
			case 0x00:
			case 0x01:
			case 0x02:
			case 0x03:
			case 0x04:
			case 0x05:
			case 0x06:
			case 0x07:
			case 0x08:
			case 0x0B:
			case 0x0C:
			case 0x0E:
			case 0x0F:
			case 0x10:
			case 0x11:
			case 0x12:
			case 0x13:
			case 0x14:
			case 0x15:
			case 0x16:
			case 0x17:
			case 0x18:
			case 0x19:
			case 0x1A:
			case 0x1B:
			case 0x1C:
			case 0x1D:
			case 0x1E:
			case 0x1F:
				bufsize += 5;
				break;
			case '\\':
			case '\'':
			case '\"':
			case '\n':
			case '\r':
			case '\t':
				bufsize += 1;
				break;
			default:
				break;
		}
	}
	return bufsize;
}

static size_t normmulti(FILE* f, const char* str){
	size_t continues;
	uint32_t val = 0;
	if(!(str[0] & 1<<6)){
		val = str[0] & 0b00111111;
		continues = 0;
	} else if(!(str[0] & 1<<5)){
		val = str[0] & 0b00011111;
		continues = 1;
	} else if(!(str[0] & 1<<4)){
		val = str[0] & 0b00001111;
		continues = 2;
	} else if(!(str[0] & 1<<3)){
		val = str[0] & 0b00000111;
		continues = 3;
	} else if(!(str[0] & 1<<2)){
		val = str[0] & 0b00000011;
		continues = 4;
	} else {
		val = str[0] & 0b00000001;
		continues = 5;
	}
	for(size_t i=1; i <= continues; i++){
		//skip check for continuation bytes (0b10xxxxxx)
		val = (val<<6) + (str[i] & 0b00111111);
	}
	print_character(f, val);
	return continues;
}

static void print_character(FILE* f, uint32_t val){
	if(val < 128){
		normascii(f, val);
	} else if (represent_in_utf8(val)){
		print_as_utf8(f, val);
	} else if (val < 65536){
		asunicodeescaped(f, val);
	} else {
		fprintf(f, "\\U%08x", val);
	}
}

static bool represent_in_utf8(uint16_t val){
	//latin + latin expanded
	//encode everything else
	return val > 10 && val <= 0x24F;
}

static void print_as_utf8(FILE* f, uint16_t val){
	char c;
	if (val < 128){
		c = val;
		fputc(c, f);
	} else if (val <= 57279){
		c = (val >> 6);
	       	c |= 0b11<<6;
	       	c &= ~(1<<5);
		fputc(c, f);
		c = val;
	       	c &= ~(1<<6);
	       	c |= 1<<7;
		fputc(c, f);
	} else {
		c = (val >> 12);
	       	c |= 0b111<<5;
	       	c &= ~(1<<4);
		fputc(c, f);
		c = (val >> 6);
	       	c |= 0b1<<7;
	       	c &= ~(1<<6);
		fputc(c, f);
		c = val;
	       	c &= ~(1<<6);
	       	c |= 1<<7;
		fputc(c, f);
	}
}


static void asunicodeescaped(FILE* f, uint16_t val){
	fprintf(f, "\\u%04x", val);
}

static size_t normascii(FILE* f, unsigned char x){
	if(x >= 0x7F){
		asunicodeescaped(f, x);
		return 0 ;
	}
	switch(x){
		case '\0':
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
		case 0x0B:
		case 0x0C:
		case 0x0E:
		case 0x0F:
		case 0x10:
		case 0x11:
		case 0x12:
		case 0x13:
		case 0x14:
		case 0x15:
		case 0x16:
		case 0x17:
		case 0x18:
		case 0x19:
		case 0x1A:
		case 0x1B:
		case 0x1C:
		case 0x1D:
		case 0x1E:
		case 0x1F:
			asunicodeescaped(f, x);
			return 0;
		case '\n':
			fputc('\\', f);
			fputc('n', f);
			return 0;
		case '\\':
			fputc('\\', f);
			fputc('\\', f);
			return 0;
		case '\'':
			fputc('\\', f);
			fputc('\'', f);
			return 0;
		case '\"':
			fputc('\\', f);
			fputc('\"', f);
			return 0;
		case '\r':
			fputc('\\', f);
			fputc('r', f);
			return 0;
		case '\t':
			fputc('\\', f);
			fputc('t', f);
			return 0;
	}
	fputc(x, f);
	return 0;
}
