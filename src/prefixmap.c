#include "CIriHelper.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <hashtable.h>


typedef struct s_1 {
	//str is 0 terminated
	char* str;
	size_t len;
} S1;
typedef struct s_S1Const {
	const char* str;
	size_t len;
} S1Const;
typedef struct s_LabelPrefix {
	S1 label;
	S1 prefix;
} LabelPrefix;
typedef struct s_LabelPrefixList {
	LabelPrefix first;
	struct s_LabelPrefixList* rest;
} LabelPrefixList;

typedef struct s_PrefixMap {
	HashTable label2pair;
	HashTable prefix2pair;
	LabelPrefixList *pairs;
} PrefixMap;

typedef S1 Key_PrefixMap;
typedef S1 Value_PrefixMap;

static LabelPrefixList* LabelPrefixList_insert(LabelPrefixList*, const char* label, size_t label_l, const char* iri, size_t iri_l);
static void free_LabelPrefixList(LabelPrefixList*);

static S1 S1_new(const char* x, size_t len);
static void release_S1(S1 x);
static void fprintf_S1(FILE*, const S1);


typedef bool (iterator_t)(void* key, void* value, void* user);

static bool S1Table_init(HashTable* table);
static void PrefixMap_release(PrefixMap*);

static size_t hash_S1(S1**, size_t);
static int compare_S1(S1**, S1**, size_t);
static const Value_PrefixMap* get_PrefixMap(PrefixMap*, const char* prefix, size_t len);
static int PrefixMap_reset_pair(PrefixMap* map, LabelPrefix* x);


static PrefixMap* internal_PrefixMap_new(bool inverse){
	PrefixMap* ret = malloc(sizeof(PrefixMap));
	if(ret == NULL){
		return NULL;
	}
	ht_setup(&ret->label2pair, sizeof(S1*), sizeof(LabelPrefix*), 10);
	ret->label2pair.hash = (hash_t) hash_S1;
	ret->label2pair.compare = (comparison_t) compare_S1;
	ret->pairs = NULL;

	//if(inverse)
	ht_setup(&ret->prefix2pair, sizeof(S1*), sizeof(LabelPrefix*), 10);
	ret->prefix2pair.hash = (hash_t) hash_S1;
	ret->prefix2pair.compare = (comparison_t) compare_S1;

	return ret;
}
PrefixMap* PrefixMap_new_inverse(){
	return internal_PrefixMap_new(true);
}
PrefixMap* PrefixMap_new(){
	return internal_PrefixMap_new(false);
}


int PrefixMap_set_prefix(PrefixMap* map, const char* label, size_t label_l, const char* iri, size_t iri_l){
	int err;
	S1Const* key;
	LabelPrefix* val;
	LabelPrefix** retval;
	if(label == NULL || map == NULL) return 1;
	//if(ht_is_initialized(&map->inv_table)){
		//TODO check if valid iri
	//}
	S1Const tmpkey = {.str=label, .len = label_l};
	key = &tmpkey;
	retval = ht_lookup(&map->label2pair, &key);
	if(retval != NULL){
		const char* oldiri = retval[0]->prefix.str;
		size_t oldiri_l = retval[0]->prefix.len;
		if(oldiri_l == iri_l && 0 == memcmp(oldiri, iri, iri_l)){
			return 0;
		}
		PrefixMap_reset_pair(map, retval[0]);
		if(iri == NULL){
			return 0;
		} 
	}
	map->pairs = LabelPrefixList_insert(map->pairs, label, label_l, iri, iri_l);
	if(map->pairs == NULL){
		return 1;
	}
	val = &map->pairs->first;
	S1* key2 = &val->label;
	ht_insert(&map->label2pair, &key2, &val);
	key2 = &val->prefix;
	ht_insert(&map->prefix2pair, &key2, &val);
	return 0;
}
static int PrefixMap_reset_pair(PrefixMap* map, LabelPrefix* pair){
	S1* key;
	LabelPrefix** retval;
	key = &pair->label;
	retval = ht_lookup(&map->label2pair, &key);
	if(retval != NULL && retval[0] == pair){
		ht_erase(&map->label2pair, &key);
	}
	key = &pair->prefix;
	retval = ht_lookup(&map->prefix2pair, &key);
	if(retval != NULL && retval[0] == pair){
		ht_erase(&map->prefix2pair, &key);
	}
	return 0;
}

static LabelPrefixList* LabelPrefixList_insert(LabelPrefixList* x, const char* label, size_t label_l, const char* iri, size_t iri_l){
	unsigned int l;
	LabelPrefixList* ret = malloc(sizeof(LabelPrefixList));
	if(ret == NULL) return x;
	ret->first.label.str = malloc(label_l+1);
	ret->first.label.len = label_l;
	l = label_l;
	sprintf(ret->first.label.str, "%.*s", l, label);
	ret->first.prefix.str = malloc(iri_l+1);
	ret->first.prefix.len = iri_l;
	l = iri_l;
	sprintf(ret->first.prefix.str, "%.*s", l, iri);
	ret->rest = x;
	fprintf(stderr, "brubru %s %s\n", ret->first.label.str, ret->first.prefix.str);
	return ret;
}


int PrefixMap_set_prefix_a(PrefixMap* map, const char* label, const char* iri){
	if(label == NULL || map == NULL) return 1;
	size_t label_l = strlen(label);
	size_t iri_l = 0;
	if(iri != NULL){
		iri_l = strlen(iri);
	}
	return PrefixMap_set_prefix(map, label, label_l, iri, iri_l);
}


char* PrefixMap_expand(PrefixMap* map, const char* label, size_t label_l, const char* suffix, size_t suffix_l)
{
	char* ret;
	if(map == NULL) return NULL;
	if(label == NULL){
		label = "";
		label_l = 0;
	}
	if(suffix == NULL){
		suffix = "";
		suffix_l = 0;
	}
	S1Const tmpkey = {.str = label, .len = label_l};
	S1Const *key = &tmpkey;
	LabelPrefix** retval;

	retval = ht_lookup(&map->label2pair, &key);
	if(retval == NULL || *retval == NULL){
		return NULL;
	}
	ret = malloc(retval[0]->prefix.len + suffix_l + 1);
	sprintf(ret, "%.*s%.*s", retval[0]->prefix.len, retval[0]->prefix.str,
					suffix_l, suffix);
	return ret;
}


char* PrefixMap_expand_a(PrefixMap* map, const char* prefix, const char* suffix)
{
	if(map == NULL) return NULL;
	size_t prefix_l;
	size_t suffix_l;
	if(prefix == NULL){
		prefix = "";
		prefix_l = 0;
	} else {
		prefix_l = strlen(prefix);
	}
	if(suffix == NULL){
		suffix = "";
		suffix_l = 0;
	} else {
		suffix_l = strlen(suffix);
	}
	return PrefixMap_expand(map, prefix, prefix_l, suffix, suffix_l);
}


void free_PrefixMap(PrefixMap* x){
	if(x == NULL) return;
	free_LabelPrefixList(x->pairs);
	ht_destroy(&x->prefix2pair);
	ht_destroy(&x->label2pair);
	free(x);
}


static void fprintf_S1(FILE* f, const S1 x){
	fprintf(f, "%.*s", x.len, x.str);
}

static size_t hash_S1(S1** x, size_t){
	size_t hash = 5381;
	for(size_t i=0; i<x[0]->len; i++){
		hash = ((hash << 5) + hash) + x[0]->str[i];
	}
	return hash;
}
static int compare_S1(S1** x, S1** y, size_t){
	if(x[0]->len != y[0]->len){
		return 1;
	}
	return memcmp(x[0]->str, y[0]->str, x[0]->len);
}


bool PrefixMap_iterate(PrefixMap* map, bool (*iter_function)(const char*, const char*, void*), void* user)
{
	bool dont_stop;
	if(map == NULL) return false;
	for(LabelPrefixList* x = map->pairs; x!= NULL; x=x->rest){
		const char* label = x->first.label.str;
		const char* prefix = x->first.prefix.str;
		dont_stop = iter_function(label, prefix, user);
		if(!dont_stop){
			return false;
		}
	}
	return true;
}

bool clone_iter(const char* label, const char* iri, void* target){
	int _err;
	_err = PrefixMap_set_prefix_a((PrefixMap*) target, label, iri);
	//TODO check error
	return true;
}

PrefixMap* PrefixMap_clone(PrefixMap* map){
	if(map == NULL) return NULL;
	PrefixMap* ret = PrefixMap_new();
	if(ret == NULL){
		return NULL;
	}
	PrefixMap_iterate(map, clone_iter, ret);
	return ret;
}

bool fprintf_iter(const char* label, const char* iri, void* target){
	fprintf(target, "%s->%s,", label, iri);
	return true;
}

void fprintf_PrefixMap(FILE* f, PrefixMap* map){
	fprintf(f, "PrefixMap{");
	PrefixMap_iterate(map, fprintf_iter, f);
	fprintf(f, "}");
}

int PrefixMap_print_compressed(PrefixMap* map, FILE* f, const char* iri){
	const char* suffix = NULL;
	if(map == NULL || f == NULL || iri == NULL){
		return 1;
	}
	if(!ht_is_initialized(&map->prefix2pair)){
		fprintf(stderr, "ERROR PrefixMap_print_compressed"
				"(no inverse mapping)\n");
		return 1;
	}
	for(const char* x=iri; *x != '\0'; x++){
		switch(*x){
			case '#':
			case '/':
				if(x[1] != '\0'){//suffix must exist
					suffix = x+1;
				}
		}
	}
	if(suffix == NULL){
		return 1;
	}
	S1Const tmpkey = {.str = iri, .len = suffix-iri};
	S1Const *key = &tmpkey;
	LabelPrefix** val = ht_lookup(&map->prefix2pair, &key);
	if(val == NULL || *val == NULL){
		return 1;
	} else {
		fprintf(f, "%.*s:%s", val[0]->label.len, val[0]->label.str, suffix);
		return 0;
	}
}

static void free_LabelPrefixList(LabelPrefixList* x){
	LabelPrefixList* tmp;
	while(x != NULL){
		tmp = x->rest;
		free(x->first.label.str);
		free(x->first.prefix.str);
		free(x);
		x = tmp;
	}
}
