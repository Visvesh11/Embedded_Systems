#include<stdio.h>
#include"LCD.h"
#define r1 RC0
#define r2 RC1
#define r3 RC2
#define r4 RC3
#define c1 RD0
#define c2 RD1
#define c3 RD2
#define c4 RD3

float a,b;
char result[50],op;
void keypad();
void calculation(char sign);

void keypad()
{
    // ROW 1
    r2=r3=r4=1;    r1=0;
    if(c1==r1)    {    dat('7');    a=7;    while(c1==r1);    }
    else if(c2==r1)    {    dat('8');    a=8;    while(c2==r1);    }
    else if(c3==r1)    {    dat('9');    a=9;    while(c3==r1);    }
    else if(c4==r1)    {    dat('/');    b=a;    op='/';    while(c4==r1);    }

    // ROW 2
    r3=r4=r1=1;    r2=0;
    if(c1==r2)    {    dat('4');    a=4;    while(c1==r2);    }
    else if(c2==r2)    {    dat('5');    a=5;    while(c2==r2);    }
    else if(c3==r2)    {    dat('6');    a=6;    while(c3==r2);    }
    else if(c4==r2)    {    dat('*');    b=a;    op='*';    while(c4==r2);    }

    // ROW 3
    r4=r1=r2=1;    r3=0;
    if(c1==r3)    {    dat('1');    a=1;    while(c1==r3);    }
    else if(c2==r3)    {    dat('2');    a=2;    while(c2==r3);    }
    else if(c3==r3)    {    dat('3');    a=3;    while(c3==r3);    }
    else if(c4==r3)    {    dat('-');    b=a;    op='-';    while(c4==r3);    }

    // ROW 4
    r1=r2=r3=1;    r4=0;
    if(c1==r4)    {    cmd(0x01);    while(c1==r4);    }
    else if(c2==r4)    {    dat('0');    a=0;    while(c2==r4);    }
    else if(c3==r4)    {    cmd(0xC0);    calculation(op);    while(c3==r4);    }
    else if(c4==r4)    {    dat('+');    b=a;    op='+';    while(c4==r4);    }
}

void calculation(char sign)
{
    switch(sign)
    {
        case '+':
            sprintf(result,"%f",b+a);
            break;
        case'-':
            sprintf(result,"%f",b-a);
            break;
        case'*':
            sprintf(result,"%f",b*a);
            break;
        case'/':
            sprintf(result,"%f",b/a);
            break;
    }
    show(result);
    cmd(0x80);
}
