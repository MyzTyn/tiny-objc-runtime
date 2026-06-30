#include <stdio.h>

#include "../runtime.h"

__attribute__((objc_root_class))
@interface Program
+ (void)hello;
@end

@implementation Program
+ (void)hello {
    printf("Hello from the mini runtime.\n");
}
@end

int main(void) {
    [Program hello];
    return 0;
}
