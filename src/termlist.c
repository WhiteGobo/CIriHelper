#include "CIriHelper_TermMap.h"
#include <string.h>
#include <stdlib.h>

#define STARTSIZE 5
#define SIZEFACTOR 1.5

typedef struct s_TermVar {
	uint8_t type; //TERMTYPE
	char* value;
	char* suffix;
} TermVar;

typedef struct s_TermList {
	TermVar* array;
	size_t array_len;
	size_t next_index;
} TermList;

static bool resize_array(TermList*);

TermList* TermList_new_unsafe(){
	TermList* ret = malloc(sizeof(TermList));
	if(ret == NULL) return NULL;
	ret->array_len = STARTSIZE;
	ret->array = malloc(ret->array_len);
	if(ret->array == NULL){
		free(ret);
		return NULL;
	}
	ret->next_index = 0;
	return ret;
}

/*
 * returns index or -1 on failure
 */
int TermList_add(TermList* x, uint8_t termtype, const char* value, const char* suffix){
	int i;
	if(x->array_len <= x->next_index){
		if(!resize_array(x)){
			return -1;
		}
		if(x->array_len <= x->next_index){
			return -1;
		}
	}
	i = x->next_index;
	x->array[i].type = termtype;
	x->array[i].value = malloc(strlen(value) + 1);
	strcpy(x->array[i].value, value);
	switch(termtype){
		case URI:
		case BNODE:
			x->array[i].suffix = NULL;
			break;
		case TYPEDLITERAL:
		case LANGLITERAL:
			if(suffix == NULL){
				x->array[i].suffix = NULL;
			} else {
				x->array[i].suffix = malloc(strlen(suffix) + 1);
				strcpy(x->array[i].suffix, suffix);
			}
			break;
		default:
	}
	x->next_index++;
	return i;
}

static bool resize_array(TermList* x){
        if(x == NULL) return false;
        size_t new_size = x->array_len * SIZEFACTOR + 1;
        TermVar* newlist = malloc(sizeof(TermVar) * new_size);
        if(newlist == NULL){
                return false;
        }
        memcpy(newlist, x->array, sizeof(Term) * x->array_len);
        free(x->array);
        x->array = newlist;
        x->array_len = new_size;
        return true;
}

Term* TermList_get(TermList* x, size_t index){
	if(index >= x->next_index){
		return NULL;
	}
	return (Term*) &x->array[index];
}

void free_TermList(TermList* x){
	if(x == NULL) return;
	for(size_t i=0; i<x->next_index; i++){
		free(x->array[i].value);
		free(x->array[i].suffix);
	}
	free(x->array);
	free(x);
}
