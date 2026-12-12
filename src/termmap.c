#include "CIriHelper_TermMap.h"
#include <string.h>

#define STARTSIZE 5

typedef bool (*ht_iterate_t) (void* key, void* value, void* user);

static size_t hash_term(Term*, size_t);
static int compare_term(Term*, Term*, size_t);

int TermMap_setup(TermMap* map, size_t value_size){
	ht_setup(map, sizeof(Term), value_size, STARTSIZE);
	map->hash = (hash_t) hash_term;
	map->compare = (comparison_t) compare_term;
	return 0;
}


TermMap_Value* TermMap_lookup(TermMap* map, const Term* x){
	return ht_lookup(map, x);
}

int TermMap_insert(TermMap* map, const Term* x, TermMap_Value* val){
	return ht_insert(map, x, val);
}

int TermMap_iterate(TermMap* map, TermMap_iterate_t* iter, void* user){
	if(!ht_iterate(map, user, (ht_iterate_t) iter)){
		return 0;
	} else {
		return 1;
	}
}


void TermMap_release(TermMap* x){
	if(x == NULL) return;
	ht_destroy(x);
}



static int compare_term(Term* x, Term* y, size_t){
	int ret;
	ret = x->type - y->type;
	if (ret != 0) return ret;
	if(x->value==NULL || y->value ==NULL){
		if(x->value != y->value){
			return 1;
		}
	} else {
		ret = strcmp(x->value, y->value);
		if (ret != 0) return ret;
	}
	if(x->suffix==NULL || y->suffix ==NULL){
		if(x->suffix != y->suffix){
			return 1;
		}
	} else {
		ret = strcmp(x->suffix, y->suffix);
		if (ret != 0) return ret;
	}
	return 0;
}

static size_t hash_term(Term* x, size_t){
	size_t byte;
	size_t hash = 5381;
	const char *tmp;
	hash = ((hash << 5) + hash) ^ x->type;
	if(x->value != NULL){
		tmp = x->value;
		while(*tmp != '\0'){
			hash = ((hash << 5) + hash) ^ *tmp;
			tmp++;
		}
	}
	if(x->suffix != NULL){
		tmp = x->suffix;
		while(*tmp != '\0'){
			hash = ((hash << 5) + hash) ^ *tmp;
			tmp++;
		}
	}
	return hash;
}

