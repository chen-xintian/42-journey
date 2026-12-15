#include "ft_printf.h"      // "ft_printf_bonus.h" for the bonus functionality.

int main(void)
{
    int n;

    n = ft_printf("Hello %s, you are %d years old (%#x)\n", "world", 42, 255);
    ft_printf("%d characters were printed\n", n);
    return (0);
}
