#include <locale.h>
#include "menu.h"

int main(void) {
    setlocale(LC_ALL, "");
    executarMenu();
    return 0;
}
