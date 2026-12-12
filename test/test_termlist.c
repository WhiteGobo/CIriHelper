#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>

#include "CIriHelper_TermMap.h"

static int parse_args(int argc, char *argv[]);
static bool test00();
static bool test01();

int main(int argc, char *argv[]){
	int err;
	err = parse_args(argc, argv);
	if(err != 0){
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}


static bool test00(){
	bool ret;
	int err;
	int index;
	Term* retterm;
	Term testterm = {
		.type = TYPEDLITERAL,
		.value = "myvalue",
		.suffix = "http://example.com/type",
	};
	TermList* termlist = TermList_new_unsafe();
	if(termlist == NULL){
		fprintf(stderr, "TermList_new_unsafe failed\n");
		return false;
	}
	for(size_t i = 0; i<30; i++){
		fprintf(stderr, "add term %d time\n", i);
	index = TermList_add(termlist, testterm.type, testterm.value, testterm.suffix);
	}
	if(index < 0){
		fprintf(stderr, "TermList_add failed\n");
		free_TermList(termlist);
		return false;
	}
	retterm = TermList_get(termlist, index);
	if(retterm == NULL){
		fprintf(stderr, "TermList_get failed(index %d)\n", index);
		free_TermList(termlist);
		return false;
	}
	ret = true;
	if(0 != strcmp(testterm.value, retterm->value)){
		ret = false;
		fprintf(stderr, "Wrong value: %s\n", retterm->value);
	}
	if(
			retterm->suffix == NULL
			|| 0 != strcmp(testterm.suffix, retterm->suffix))
	{
		ret = false;
		fprintf(stderr, "Wrong suffix: %s\n", retterm->suffix);
	}
	if(retterm->type != testterm.type){
		ret = false;
		fprintf(stderr, "Wrong type: %d\n", retterm->type);
	}
	free_TermList(termlist);
	return ret;
}


static bool find_number (Term* key, TermMap_Value* value, void* user);
static bool test01(){
	int err;
	int *val;
	int input = 3;
	TermMap map;
	Term testterm = {
		.type = TYPEDLITERAL,
		.value = "myvalue",
		.suffix = "http://example.com/type",
	};
	err = TermMap_setup(&map, sizeof(int));
	if(err != 0){
		fprintf(stderr, "TermMap_setup failed\n");
		return false;
	}
	err = TermMap_insert(&map, &testterm, &input);
	if(err != 0){
		fprintf(stderr, "TermMap_insert failed\n");
		return false;
	}

	val = TermMap_lookup(&map, &testterm);
	if(val == NULL){
		fprintf(stderr, "TermMap_lookup failed\n");
		return false;
	}
	if(*val != input){
		fprintf(stderr, "TermMap_lookup returned wrong value\n");
		return false;
	}

	if(0 == TermMap_iterate(&map, find_number, &input)){
		fprintf(stderr, "TermMap_iterate with find_number didnt find input\n");
		return false;
	}
	TermMap_release(&map);
	return true;
}
static bool find_number (Term* key, TermMap_Value* value, void* user){
	int* val = (int*) value;
	int* query = (int*) user;
	if(*val == *query){
		return false;
	} else {
		return true;
	}
}

static struct option parse_options[] = {
	{"test00", no_argument, NULL, '0'},
	{"test01", no_argument, NULL, '1'},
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
			default:
				fprintf(stderr, "unrecognized argument\n");
				err = 1;
				break;
		}
	}
	return err;
}
