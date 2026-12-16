#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>

#include "CIriHelper_N3.h"

static int parse_args(int argc, char *argv[]);
static bool test00();

int main(int argc, char *argv[]){
	int err;
	err = parse_args(argc, argv);
	if(err != 0){
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}


#define i00 "abcd0123"
#define i01 "\u0000\t\u000B\f\u000e&([]\u007F"
//<80>߿ࠀ࿿က쿿퀀퟿ �𐀀𿿽񀀀󿿽􀀀􏿽"
#define i02 "\x3C\x38\x30\x3E\xDF\xBF\xE0\xA0\x80\xE0\xBF\xBF\xE1\x80\x80\xEC\xBF\xBF\xED\x80\x80\xED\x9F\xBF\xEE\x80\x80\x20\xEF\xBF\xBD\xF0\x90\x80\x80\xF0\xBF\xBF\xBD\xF1\x80\x80\x80\xF3\xBF\xBF\xBD\xF4\x80\x80\x80\xF4\x8F\xBF\xBD\x22"
#define i03 "\u0000\u0001\u0002\u0003\u0004\u0005\u0006\u0007\b\t\u000b\f\u000E\u000F\u0010\u0011\u0012\u0013\u0014\u0015\u0016\u0017\u0018\u0019\u001A\u001B\u001C\u001D\u001E\u001F"

#define i04 " !\"#$%&():;<=>?@[]^_`{|}~"
#define i05 "x'y"
#define i06 "x''y"
#define i07 "x\"y"
#define i08 "x\"\"y"
#define i09 "test-\\"
#define i10 "\t"
#define i11 "\b"
#define i12 "\n\x0A"
#define i13 "\r"
#define i14 "\f"
#define i15 "\\"
#define i16 "\u000F"
#define i17 "\\u000F"
#define i18 "\\u006a"
#define i19 "\\u006A"
#define i20 "Königin"
#define i21 "\\' \\\" \\\\ \\n \\t"

static void _myprint(const char* label, const char* str, size_t l){
	fprintf(stderr, "%s: <%.*s>\n", label, l, str);
	//for(size_t i=0; i<l; i++){
	//	fprintf(stderr, "%02X ", str[i]);
	//}
	//fprintf(stderr, "\n");
	char* tmp = normalize_as_n3(str, l);
	fprintf(stderr, "-> <%s>\n", tmp);
	free(tmp);
}
#define myprint(LABEL, VAL) _myprint( LABEL, VAL , sizeof( VAL )-1)
static bool test00(){
	myprint("00", i00);
	myprint("01", i01);
	myprint("02", i02);
	myprint("03", i03);
	myprint("04", i04);
	myprint("05", i05);
	myprint("06", i06);
	myprint("07", i07);
	myprint("08", i08);
	myprint("09", i09);
	myprint("10", i10);
	myprint("11", i11);
	myprint("12", i12);
	myprint("13", i13);
	myprint("14", i14);
	myprint("15", i15);
	myprint("16", i16);
	myprint("17", i17);
	myprint("18", i18);
	myprint("19", i19);
	myprint("20", i20);
	myprint("21", i21);
	fprintf(stderr, "WARNING Missing testing of values\n");
	return true;
}


static struct option parse_options[] = {
	{"test00", no_argument, NULL, '0'},
        {NULL, 0, NULL, 0}
};

static int parse_args(int argc, char *argv[]){
	int err = 0;
	int c = 0;
	int option_index;
	const char* tmp;
	while(c != -1){
		c = getopt_long(argc, argv, "",
				parse_options, &option_index);
		switch(c){
			case -1: //end of arguments
				break;
			case '0':
				if(!test00()){
					err = 1;
				}
				break;
			default:
				fprintf(stderr, "unrecognized argument\n");
				err = 1;
				break;
		}
	}
	return err;
}
