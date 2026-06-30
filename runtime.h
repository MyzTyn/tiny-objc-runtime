#pragma once

#include <stdint.h>

typedef const char *SEL;
typedef struct objc_object *id;
typedef struct objc_class *Class;
typedef void (*IMP)(id, SEL, ...);

struct objc_object {
    Class isa;
};

struct method_t {
    int32_t name;
    int32_t types;
    int32_t imp;
};

struct method_list_t {
    uint32_t entsizeAndFlags;
    uint32_t count;
    struct method_t first;
};

struct class_ro_t {
    uint32_t flags;
    uint32_t instanceStart;
    uint32_t instanceSize;
#ifdef __LP64__
    uint32_t reserved;
#endif
    const uint8_t *ivarLayout;
    const char *name;
    const struct method_list_t *baseMethods;
};

struct objc_class {
    Class isa;
    Class super_class;
    void *cache;
    void *vtable;
    const struct class_ro_t *ro_data;
};

extern uint8_t _objc_empty_cache;

IMP objc_msg_lookup(id self, SEL op);
IMP objc_msg_lookup_or_die(id self, SEL op);
const char *class_getName(Class cls);
