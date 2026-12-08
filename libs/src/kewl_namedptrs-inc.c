/**
 * C eXTRA LiBRARiES & TOOLS
 * Library: KeWL
 * File: kewl_namedptrs-inc.c
 * Copyright (c) 2026 Javier Santo Domingo (j-a-s-d@coderesearchlabs.com)
 */

typedef struct KEWL_NAMEDPTRS_ALIGNMENT kewl_namedptrs_node_dt {
    struct kewl_namedptrs_node_dt* next;
    void* pointer;
    char* token;
    uint8_t checksum;
} kewl_namedptrs_node_dt;

unit_container(namedptrs_, {
    kewl_namedptrs_hash_fn hash;
}) = {NULL};

#define DO_HASH(tkn) namedptrs_.hash(tkn, KEWL_NAMEDPTRS_SIZE)
#define VAR_HASH(var, tkn) KEWL_NAMEDPTRS_TYPE var = DO_HASH(tkn)
#define EACH_NODE(np, idx, node, blk) \
    LOOP_VAR_TIMES(idx, KEWL_NAMEDPTRS_SIZE) { \
        kewl_namedptrs_node_dt* node = np[idx]; \
        blk \
    }

kewl_namedptrs_dt* kewl_namedptrs_create(kewl_namedptrs_hash_fn hash_function) {
    if (hash_function == NULL) return NULL;
    namedptrs_.hash = hash_function;
    RET_CALLOC(kewl_namedptrs_dt, KEWL_NAMEDPTRS_SIZE, EMPTY_BLOCK);
}

static inline bool namedptrs_is(kewl_namedptrs_node_dt* node, uint8_t checksum, const char* token) {
    return node->checksum == checksum && strcmp(node->token, token) == 0;
}

static inline kewl_namedptrs_node_dt* namedptrs_fetch(kewl_namedptrs_node_dt* node, const char* token) {
    uint8_t checksum = crc8_string(token);
    while (assigned(node)) {
        if (namedptrs_is(node, checksum, token))
            return node;
        node = node->next;
    }
    return NULL;
}

bool kewl_namedptrs_has(kewl_namedptrs_dt* const np, const char* token) {
    return assigned(np) && assigned(token) &&
        assigned(namedptrs_fetch(np[DO_HASH(token)], token));
}

bool kewl_namedptrs_remove(kewl_namedptrs_dt* const np, const char* token) {
    if (assigned(np) && assigned(token)) {
        VAR_HASH(h, token);
        kewl_namedptrs_node_dt* node = np[h];
        kewl_namedptrs_node_dt* last = NULL;
        uint8_t checksum = crc8_string(token);
        while (assigned(node)) {
            if (namedptrs_is(node, checksum, token)) {
                if (last == NULL) {
                    kewl_namedptrs_node_dt* tmp = np[h]->next;
                    ce_free(np[h]->token);
                    ce_free(np[h]);
                    np[h] = tmp;
                } else {
                    last->next = node->next;
                    ce_free(node->token);
                    ce_free(node);
                }
                return true;
            }
            last = node;
            node = node->next;
        }
    }
    return false;
}

bool kewl_namedptrs_add(kewl_namedptrs_dt* const np, const char* token, void* pointer) {
    if (np == NULL || token == NULL)
        return false;
    VAR_HASH(h, token);
    if (assigned(namedptrs_fetch(np[h], token)))
        return false;
    VAR_MALLOC(new_node, kewl_namedptrs_node_dt);
    if (new_node == NULL)
        return false;
    new_node->token = strdup(token);
    new_node->checksum = crc8_string(token);
    if (new_node->token == NULL)
        return false;
    new_node->pointer = pointer;
    new_node->next = np[h];
    np[h] = new_node;
    return true;
}

ssize_t kewl_namedptrs_count(kewl_namedptrs_dt* const np) {
    ssize_t result = 0;
    if (assigned(np)) {
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                result++;
                node = node->next;
            }
        });
    }
    return result;
}

void kewl_namedptrs_clear(kewl_namedptrs_dt* const np) {
    if (assigned(np)) {
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                kewl_namedptrs_node_dt* tmp = node;
                node = node->next;
                ce_free(tmp->token);
                ce_free(tmp);
            }
            np[i] = NULL;
        });
    }
}

char* kewl_namedptrs_stringify_names(kewl_namedptrs_dt* const np, char separator) {
    char* result = NULL;
    if (assigned(np)) {
        ssize_t count = 0;
        ssize_t len = 0;
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                if (assigned(node->token)) {
                    count++;
                    len += strlen(node->token);
                }
                node = node->next;
            }
        });
        if (count > 0 && len > 0) {
            ssize_t last = len + count - 1;
            // NOTE: here keep the + 2 since the separator is 2 bytes long, so the
            // last write needs an extra byte (besides we place a NULL in the end)
            // otherwise valgrind will mark this as an error (an invalid write).
            result = TYPE_MALLOC(char, last + 2);
            if (assigned(result)) {
                const char* sep = strchar(separator);
                result[0] = CHARS_NULL;
                EACH_NODE(np, i, node, {
                    while (assigned(node)) {
                        if (assigned(node->token))
                            UNUSED(strcat(strcat(result, node->token), sep));
                        node = node->next;
                    }
                });
                result[last] = CHARS_NULL;
            }
        } else
            result = strdup(STRINGS_NOTHING);
    }
    return result;
}

bool kewl_namedptrs_set_pointer(kewl_namedptrs_dt* const np, const char* token, void* pointer) {
    if (both_assigned(np, token)) {
        kewl_namedptrs_node_dt* node = namedptrs_fetch(np[DO_HASH(token)], token);
        if (assigned(node)) {
            node->pointer = pointer;
            return true;
        }
    }
    return false;
}

void* kewl_namedptrs_get_pointer(kewl_namedptrs_dt* const np, const char* token) {
    if (both_assigned(np, token)) {
        kewl_namedptrs_node_dt* node = namedptrs_fetch(np[DO_HASH(token)], token);
        if (assigned(node))
            return node->pointer;
    }
    return NULL;
}

bool kewl_namedptrs_has_pointer(kewl_namedptrs_dt* const np, const char* token) {
    if (both_assigned(np, token)) {
        kewl_namedptrs_node_dt* node = namedptrs_fetch(np[DO_HASH(token)], token);
        return both_assigned(node, node->pointer);
    }
    return false;
}

ssize_t kewl_namedptrs_count_references(kewl_namedptrs_dt* const np, void* pointer) {
    ssize_t result = 0;
    if (assigned(np)) {
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                if (node->pointer == pointer) result++;
                node = node->next;
            }
        });
    }
    return result;
}

ssize_t kewl_namedptrs_count_pointers(kewl_namedptrs_dt* const np) {
    ssize_t result = 0;
    if (assigned(np)) {
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                if (assigned(node->pointer)) result++;
                node = node->next;
            }
        });
    }
    return result;
}

bool kewl_namedptrs_null_pointers(kewl_namedptrs_dt* const np) {
    if (assigned(np)) {
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                node->pointer = NULL;
                node = node->next;
            }
        });
        return true;
    }
    return false;
}

void kewl_namedptrs_loop(kewl_namedptrs_dt* const np, kewl_namedptr_callback_fn cb) {
    if (both_assigned(np, cb))
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                cb(np, node->token, node->pointer);
                node = node->next;
            }
        });
}

void kewl_namedptrs_loop_with_reference(kewl_namedptrs_dt* const np, kewl_namedptr_with_reference_callback_fn cb, void* ref) {
    if (both_assigned(np, cb))
        EACH_NODE(np, i, node, {
            while (assigned(node)) {
                cb(np, node->token, node->pointer, ref);
                node = node->next;
            }
        });
}

void kewl_namedptrs_destroy(kewl_namedptrs_dt* const np) {
    if (assigned(np)) {
        kewl_namedptrs_clear(np);
        ce_free(np);
    }
}

#undef EACH_NODE
#undef VAR_HASH
#undef DO_HASH

