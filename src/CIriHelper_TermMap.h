#pragma once

#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

#include <hashtable.h>

typedef HashTable TermMap;
typedef void TermMap_Value;
typedef struct s_Term Term;

/**
 * Stops iteration if returned false.
 */
typedef bool (*TermMap_iterate_t) (Term* key, TermMap_Value* value, void* user);

#ifndef RDF_TERMTYPE_DEFINED
#define RDF_TERMTYPE_DEFINED
typedef enum {
        URI = 0,
        BNODE = 1,
        TYPEDLITERAL = 2,
        LANGLITERAL = 3
} TERMTYPE;
#endif

typedef struct s_Term {
	uint8_t type; //TERMTYPE
	const char* value;
	const char* suffix;
} Term;


int TermMap_setup(TermMap*, size_t value_size);

TermMap_Value* TermMap_lookup(TermMap*, const Term*);

int TermMap_insert(TermMap*, const Term*, TermMap_Value*);

/**
 *  Return 0 if run through without stop
 */
int TermMap_iterate(TermMap*, TermMap_iterate_t*, void* user);

void TermMap_release(TermMap*);
