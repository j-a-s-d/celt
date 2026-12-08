/**
 * C eXTRA LiBRARiES & TOOLS
 * Library: KeWL
 * File: kewl_namedptrs-inc.h
 * Copyright (c) 2026 Javier Santo Domingo (j-a-s-d@coderesearchlabs.com)
 */

#pragma once

#ifndef KEWL
#warning This is intended to be part of the KeWL C Library.
#endif

/*
    This is a simple string-pointer dictionary
    based on a hash set for storing unique string tokens.
    It does not take ownership of any pointer.
*/

#ifndef KEWL_NAMEDPTRS_ALIGNMENT
    #define KEWL_NAMEDPTRS_ALIGNMENT MEH_DEFAULT_ALIGNMENT
#endif

#ifndef KEWL_NAMEDPTRS_SIZE
    #define KEWL_NAMEDPTRS_SIZE 997
#endif

#ifndef KEWL_NAMEDPTRS_FUNCTION
    #define KEWL_NAMEDPTRS_FUNCTION djb2_hash
#endif

#ifndef KEWL_NAMEDPTRS_TYPE
    #define KEWL_NAMEDPTRS_TYPE uint32_t
#endif

typedef struct kewl_namedptrs_node_dt *kewl_namedptrs_dt;
typedef KEWL_NAMEDPTRS_TYPE (*kewl_namedptrs_hash_fn)(const char* string, KEWL_NAMEDPTRS_TYPE size);

typedef void (*kewl_namedptr_callback_fn)(kewl_namedptrs_dt* np, const char* name, void* pointer);
typedef void (*kewl_namedptr_with_reference_callback_fn)(kewl_namedptrs_dt* np, const char* name, void* pointer, void* ref);

kewl_namedptrs_dt* kewl_namedptrs_create(kewl_namedptrs_hash_fn hash_function);
static inline kewl_namedptrs_dt* kewl_namedptrs_make(void) {
    return kewl_namedptrs_create(KEWL_NAMEDPTRS_FUNCTION);
}
bool kewl_namedptrs_has(kewl_namedptrs_dt* np, const char* token);
bool kewl_namedptrs_add(kewl_namedptrs_dt* np, const char* token, void* pointer);
bool kewl_namedptrs_remove(kewl_namedptrs_dt* np, const char* token);

bool kewl_namedptrs_set_pointer(kewl_namedptrs_dt* np, const char* token, void* pointer);
void* kewl_namedptrs_get_pointer(kewl_namedptrs_dt* np, const char* token);
bool kewl_namedptrs_has_pointer(kewl_namedptrs_dt* np, const char* token);
ssize_t kewl_namedptrs_count_pointers(kewl_namedptrs_dt* np);
bool kewl_namedptrs_null_pointers(kewl_namedptrs_dt* np);
ssize_t kewl_namedptrs_count_references(kewl_namedptrs_dt* np, void* pointer);

void kewl_namedptrs_loop(kewl_namedptrs_dt* np, kewl_namedptr_callback_fn cb);
void kewl_namedptrs_loop_with_reference(kewl_namedptrs_dt* np, kewl_namedptr_with_reference_callback_fn cb, void* ref);

char* kewl_namedptrs_stringify_names(kewl_namedptrs_dt* np, char separator);
ssize_t kewl_namedptrs_count(kewl_namedptrs_dt* np);
void kewl_namedptrs_clear(kewl_namedptrs_dt* np);
void kewl_namedptrs_destroy(kewl_namedptrs_dt* np);


