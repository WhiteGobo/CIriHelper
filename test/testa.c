#include "CIriHelper.h"
#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>

static int parse_args(int argc, char *argv[]);
static bool test00();
static bool test01();
static bool test02();
static bool test03();

int main(int argc, char *argv[]){
	int err;
	err = parse_args(argc, argv);
	if(err != 0){
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}

static bool test00(){
	int err = 0;
	char* tmp = NULL;
	PrefixMap* x = PrefixMap_new();
	
	err = PrefixMap_set_prefix_a(x, "ex", "http://example.org/example#");

	fprintf(stderr, "After setting prefixes:\n");
	fprintf_PrefixMap(stderr, x);
	fprintf(stderr, "\n");
	tmp = PrefixMap_expand_a(x, "ex", "test00");
	if(tmp != NULL){
		err = strcmp(tmp, "http://example.org/example#test00");
		if(err != 0){
			fprintf(stderr, "ERROR  PrefixMap_expand_a"
					"(wrong expand): %s\n", tmp);
		}
	} else {
		fprintf(stderr, "ERROR  PrefixMap_expand_a(expand NULL)\n");
		err = 1;
	}
	free(tmp);
	free_PrefixMap(x);
	if(err != 0){
		return false;
	}
	return true;
}

static bool test01(){
	int err = 0;
	char* tmp = NULL;
	PrefixMap* clone;
	PrefixMap* x = PrefixMap_new();
	
	err = PrefixMap_set_prefix_a(x, "ex", "http://example.org/example#");
	err = PrefixMap_set_prefix_a(x, "ex", "http://example.org/example#");
	fprintf(stderr, "After setting prefixes:\n");
	fprintf_PrefixMap(stderr, x);
	fprintf(stderr, "\n");
	clone = PrefixMap_clone(x);
	fprintf(stderr, "Clone:\n");
	fprintf_PrefixMap(stderr, x);
	fprintf(stderr, "\n");
	free_PrefixMap(x);
	if(clone == NULL){
		fprintf(stderr, "ERROR PrefixMap_clone failed\n");
		return false;
	}
	tmp = PrefixMap_expand_a(clone, "ex", "test00");
	if(tmp != NULL){
		err = strcmp(tmp, "http://example.org/example#test00");
		if(err != 0){
			fprintf(stderr, "ERROR  PrefixMap_expand_a in clone"
					"(wrong expand): %s\n", tmp);
		}
		fprintf(stderr, "brubru %s\n", tmp);
	} else {
		fprintf(stderr, "ERROR  PrefixMap_expand_a in clone"
				"(expand NULL)\n");
		err = 1;
	}
	free(tmp);
	free_PrefixMap(clone);
	if(err != 0){
		return false;
	}
	return true;
}

static bool test02(){
	int err = 0;
	char* tmp = NULL;
	PrefixMap* x = PrefixMap_new();
	
	err = PrefixMap_set_prefix_a(x, "ex", "http://example.org/example#");
	err = PrefixMap_set_prefix_a(x, "ex", NULL);
	tmp = PrefixMap_expand_a(x, "ex", "test00");
	if(tmp != NULL){
		err = strcmp(tmp, "http://example.org/example#test00");
		if(err == 0){
			fprintf(stderr, "ERROR  PrefixMap_expand_a in clone"
					"(wrong expand): %s\n", tmp);
			err = 1;
		} else {
			err = 0;
		}
		//TODO im not sure if expand should return anything
		//	when the prefix is deleted
		fprintf(stderr, "brubru %s\n", tmp);
	} else {
		fprintf(stderr, "expand returned nothing\n");
		err = 0;
	}
	free(tmp);
	free_PrefixMap(x);
	if(err != 0){
		return false;
	}
	return true;
}

static bool test03(){
	int err = 0;
	char* tmp = NULL;
	PrefixMap* x = PrefixMap_new_inverse();
	
	err = PrefixMap_set_prefix_a(x, "ex", "http://example.org/example#");

	fprintf(stderr, "After setting prefixes:\n");
	fprintf_PrefixMap(stderr, x);
	fprintf(stderr, "\n");

	err = PrefixMap_print_compressed(x, stderr, "http://example.org/example#test");
	if(err != 0){
		fprintf(stderr, "Failed to print compressed version\n");
	}
	free_PrefixMap(x);
	if(err != 0){
		return false;
	}
	return true;
}

//TODO handling of empty set and expand


static struct option parse_options[] = {
	{"test00", no_argument, NULL, '0'},
	{"test01", no_argument, NULL, '1'},
	{"test02", no_argument, NULL, '2'},
	{"test03", no_argument, NULL, '3'},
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
			case '1':
				if(!test01()){
					err = 1;
				}
				break;
			case '2':
				if(!test02()){
					err = 1;
				}
				break;
			case '3':
				if(!test03()){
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
