#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdarg.h>

// Function to calculate the sum of given arguments
int sum(int count, ...) {
    int total = 0;

    // Initialize the argument list
    va_list args;
    va_start(args, count);

    // Loop through the arguments
    for (int i = 0; i < count; i++) {
        total += va_arg(args, int); // Get the next argument
    }

    // Clean up
    va_end(args);

    return total;
}

int main() {
    printf("Sum of 3, 5, 10 is: %d\n", sum(3, 3, 5, 10));
    printf("Sum of 1, 2, 3, 4, 5 is: %d\n", sum(5, 1, 2, 3, 4, 5));

    return 0;
}



The stdarg.h header defines a variable type va_list and three macros which can be used to get the arguments in a 
function when the number of arguments are not known
i.e. variable number of arguments.

*/

