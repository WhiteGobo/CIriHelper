#include "CIriHelper.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <hashtable.h>


typedef struct s_PrefixMap {
	HashTable table;
} PrefixMap;

typedef struct s_1 {
	//str is 0 terminated
	char* str;
	size_t len;
} S1;
typedef S1 Key_PrefixMap;
typedef S1 Value_PrefixMap;

static S1 S1_new(const char* x, size_t len);
static void release_S1(S1 x);
static void fprintf_S1(FILE*, const S1);


typedef bool (iterator_t)(void* key, void* value, void* user);

static bool PrefixMap_init(PrefixMap*);
static void PrefixMap_release(PrefixMap*);

static size_t hash_PrefixMap(Key_PrefixMap*, size_t);
static int compare_PrefixMap(Key_PrefixMap*, Key_PrefixMap*, size_t);
static int insert_PrefixMap(PrefixMap*, const char* prefix, size_t prefix_len, const char* expand, size_t expand_len);
static const Value_PrefixMap* get_PrefixMap(PrefixMap*, const char* prefix, size_t len);


PrefixMap* PrefixMap_new(){
	PrefixMap* ret = malloc(sizeof(PrefixMap));
	if(ret == NULL){
		return NULL;
	}
	if(PrefixMap_init(ret)){
		return ret;
	} else {
		free(ret);
		return NULL;
	}
	return ret;
}

static bool PrefixMap_init(PrefixMap* map){
	ht_setup(&map->table, sizeof(Key_PrefixMap), sizeof(Value_PrefixMap), 10);
	map->table.hash = (hash_t) hash_PrefixMap;
	map->table.compare = (comparison_t) compare_PrefixMap;
	return true;
}


int PrefixMap_set_prefix(PrefixMap* map, const char* label, size_t label_l, const char* iri, size_t iri_l){
	if(label == NULL || map == NULL) return 1;
	int err;
	Key_PrefixMap key = S1_new(label, label_l);
	Value_PrefixMap *oldvalue = ht_lookup(&map->table, &key);
	if(oldvalue != NULL){
		release_S1(*oldvalue);
		if(iri == NULL){
			err = ht_erase(&map->table, &key);
		} else {
			*oldvalue = S1_new(iri, iri_l);
		}
		release_S1(key);
		return 0;
	}
	if(iri == NULL){
		release_S1(key);
		return 0;
	}

	Value_PrefixMap value = S1_new(iri, iri_l);
	//TODO replace already used
	err = ht_insert(&map->table, &key, &value);
	if (err != 0){
		release_S1(key);
		release_S1(value);
	}
	return err;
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


char* PrefixMap_expand(PrefixMap* map, const char* prefix, size_t prefix_l, const char* suffix, size_t suffix_l)
{
	if(map == NULL) return NULL;
	char* ret, *tmp;
	const Value_PrefixMap* val;
	if(prefix == NULL){
		prefix = "";
		prefix_l = 0;
	}
	if(suffix == NULL){
		suffix = "";
		suffix_l = 0;
	}

	val = get_PrefixMap(map, prefix, prefix_l);
	if (val == NULL){
		return NULL;
	}
	ret = malloc(suffix_l + val->len + 1);
	tmp = ret + val->len;
	memcpy(ret, val->str, val->len);
	memcpy(tmp, suffix, suffix_l);
	tmp[suffix_l] = '\0';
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
	PrefixMap_release(x);
	free(x);
}


static const Value_PrefixMap* get_PrefixMap(PrefixMap* map, const char* prefix, size_t len){
	Key_PrefixMap key = S1_new(prefix, len);
	Value_PrefixMap* val;
	val = ht_lookup(&map->table, &key);
	release_S1(key);
	if (val != NULL){
		return val;
	}
	return NULL;
}

static S1 S1_new(const char* x, size_t len){
	S1 ret;
	ret.len = len;
	ret.str = malloc(len + 1);
	memcpy(ret.str, x, len);
	ret.str[len] = '\0';
	return ret;
}

static void release_S1(S1 x){
	free(x.str);
}
static void fprintf_S1(FILE* f, const S1 x){
	fprintf(f, "%.*s", x.len, x.str);
}



static size_t hash_PrefixMap(Key_PrefixMap* key, size_t){
	size_t hash = 5381;
	for(const char* x = key->str; *x!='\0'; x++){
		hash = ((hash << 5) + hash) + *x;
	}
	return hash;
}

static int compare_PrefixMap(Key_PrefixMap* first, Key_PrefixMap* second, size_t){
	return strcmp(first->str, second->str);
}


static bool qqremove(Key_PrefixMap* key, Value_PrefixMap* value, void* _user){
	release_S1(*key);
	release_S1(*value);
	return true;
}

static void PrefixMap_release(PrefixMap* map){
	ht_iterate_remove(&map->table, NULL, (iterator_t*) qqremove);
	ht_clear(&map->table);
	ht_destroy(&map->table);
}

struct s_ContextIterate {
	void* user;
	bool (*iter_function)(const char*, const char*, void*);
};

static bool iterwrap(Key_PrefixMap* key, Value_PrefixMap* value, struct s_ContextIterate* user)
{
	return user->iter_function(key->str, value->str, user->user);
}

bool PrefixMap_iterate(PrefixMap* map, bool (*iter_function)(const char*, const char*, void*), void* user)
{
	struct s_ContextIterate data = {
		.user = user,
		.iter_function = iter_function,
	};
	return ht_iterate(&map->table, &data, (iterator_t*) iterwrap);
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
