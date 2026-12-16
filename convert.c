#include<stdio.h>

void print_banner(void)
{
    printf("+------------------------------------------+\n");
    printf("|       UNIT & NUMBER-BASE CONVERTER       |\n");
    printf("|    C / F  |  km / mi  |  DEC / BIN / HEX |\n");
    printf("+------------------------------------------+\n\n");
}

void print_menu(void)
{
    printf("+------------------------------------------+\n");
    printf("|                MAIN MENU                 |\n");
    printf("+------------------------------------------+\n");
    printf("|  [1] Celsius to Fahrenheit               |\n");
    printf("|  [2] Fahrenheit to Celsius               |\n");
    printf("|  [3] Kilometres to Miles                 |\n");
    printf("|  [4] Miles to Kilometres                 |\n");
    printf("|  [5] Decimal to Binary                   |\n");
    printf("|  [6] Decimal to Hexadecimal              |\n");
    printf("|  [7] Binary to Decimal                   |\n");
    printf("|  [8] Hexadecimal to Decimal              |\n");
    printf("|  [0] Exit                                |\n");
    printf("+------------------------------------------+\n");
}

void clear_input(){
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF){

    }
}

int main()
{
    print_banner();
    print_menu();


    return 0;
}
