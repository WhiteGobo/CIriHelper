#pragma once

#include <stddef.h>
#include <stdio.h>

typedef struct s_PrefixMap PrefixMap;

PrefixMap* PrefixMap_new();
/*
 * Also supports print_compressed
 * Check that prefix ends with one of '#', '/', '/' or '?'
 */
PrefixMap* PrefixMap_new_inverse();

int PrefixMap_set_prefix(PrefixMap*, const char* label, size_t label_l, const char* iri, size_t iri_l);
int PrefixMap_set_prefix_a(PrefixMap*, const char* label, const char* iri);
char* PrefixMap_expand(PrefixMap*, const char* prefix, size_t prefix_l, const char* suffix, size_t suffix_l);
char* PrefixMap_expand_a(PrefixMap*, const char* prefix, const char* suffix);
int PrefixMap_print_compressed(PrefixMap*, FILE*, const char* iri);

bool PrefixMap_iterate(PrefixMap*, bool (*iter_function)(const char*, const char*, void*), void* user);

PrefixMap* PrefixMap_clone(PrefixMap*);
void free_PrefixMap(PrefixMap*);

void fprintf_PrefixMap(FILE*, PrefixMap*);
