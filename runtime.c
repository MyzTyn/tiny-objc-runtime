#include "runtime.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

uint8_t _objc_empty_cache = 0;

static uint32_t method_entry_size(const struct method_list_t *list) {
    return list->entsizeAndFlags & 0x0000FFFCu;
}

static SEL method_getName(const struct method_t *method) {
    uintptr_t field = (uintptr_t)&method->name;
    return *(SEL *)(field + method->name);
}

static IMP method_getImp(const struct method_t *method) {
    uintptr_t field = (uintptr_t)&method->imp;
    return (IMP)(field + method->imp);
}

static const struct method_t *class_findMethod(Class cls, SEL op) {
    while (cls) {
        const struct class_ro_t *ro = cls->ro_data;
        if (ro != NULL && ro->baseMethods != NULL) {
            const struct method_list_t *list = ro->baseMethods;
            const uint32_t entrySize = method_entry_size(list);
            const char *entries = (const char *)&list->first;

            for (uint32_t i = 0; i < list->count; i++) {
                const struct method_t *method =
                    (const struct method_t *)(entries + (i * entrySize));
                if (strcmp(method_getName(method), op) == 0) {
                    return method;
                }
            }
        }

        cls = cls->super_class;
    }

    return NULL;
}

const char *class_getName(Class cls) {
    if (cls == NULL || cls->ro_data == NULL || cls->ro_data->name == NULL) {
        return "<unknown>";
    }

    return cls->ro_data->name;
}

IMP objc_msg_lookup(id self, SEL op) {
    if (self == NULL || op == NULL) {
        return NULL;
    }

    Class cls = self->isa;
    if (cls == NULL) {
        return NULL;
    }

    const struct method_t *method = class_findMethod(cls, op);
    if (method == NULL) {
        return NULL;
    }

    return method_getImp(method);
}

IMP objc_msg_lookup_or_die(id self, SEL op) {
    IMP imp = objc_msg_lookup(self, op);
    if (imp != NULL) {
        return imp;
    }

    const char *className = "<nil>";
    if (self != NULL && self->isa != NULL) {
        className = class_getName(self->isa);
    }

    fprintf(stderr, "objc_msgSend: selector '%s' not found on class '%s'\n",
            op != NULL ? op : "<null>", className);
    abort();
}
