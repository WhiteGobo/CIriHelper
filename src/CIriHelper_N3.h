#pragma once

#include <stddef.h>
#include <stdio.h>

/**
 * https://www.w3.org/TeamSubmission/n3/#escaping
 */
void fprintf_as_n3(FILE*, const char*, size_t);

//char* encode_as_n3(const char*, size_t);
char* normalize_as_n3(const char* str, size_t l);
