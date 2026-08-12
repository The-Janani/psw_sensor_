#include <stdio.h>
#include <stdint.h>

union PSW
{
    uint8_t value;

    struct
    {
        unsigned P  : 1;
        unsigned unused : 1;
        unsigned OV : 1;
        unsigned RS0 : 1;
        unsigned RS1 : 1;
        unsigned F0 : 1;
        unsigned AC : 1;
        unsigned CY : 1;
    } bits;
};

int main()
{
    union PSW psw;

    psw.value = 0x00;

    printf("Initial PSW : 0x%02X\n", psw.value);

    psw.bits.CY = 1;

    printf("\nSet Carry\n");
    printf("PSW : 0x%02X\n", psw.value);

    psw.bits.OV = 1;

    printf("\nSet Overflow\n");
    printf("PSW : 0x%02X\n", psw.value);

    psw.bits.RS0 = 0;
    psw.bits.RS1 = 1;

    printf("\nSelect Register Bank 2\n");
    printf("PSW : 0x%02X\n", psw.value);

    psw.bits.CY = 0;

    printf("\nClear Carry\n");
    printf("PSW : 0x%02X\n", psw.value);

    psw.bits.AC = 1;

    printf("\nSet Auxiliary Carry\n");
    printf("PSW : 0x%02X\n", psw.value);

    psw.bits.F0 = 1;

    printf("\nSet F0\n");
    printf("PSW : 0x%02X\n", psw.value);

    psw.bits.P = 1;

    printf("\nSet Parity\n");
    printf("PSW : 0x%02X\n", psw.value);

    return 0;
}
