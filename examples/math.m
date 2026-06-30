#include <stdio.h>

#include "../runtime.h"

__attribute__((objc_root_class))
@interface Math
+ (int)addA:(int)a b:(int)b;
+ (int)absValue:(int)value;
@end

@implementation Math
+ (int)addA:(int)a b:(int)b {
    return a + b;
}

+ (int)absValue:(int)value {
    return value < 0 ? -value : value;
}
@end

int main(void) {
    int sum = [Math addA:15 b:20];
    int absValue = [Math absValue:-7];

    printf("15 + 20 = %d\n", sum);
    printf("abs(-7) = %d\n", absValue);
    return 0;
}
