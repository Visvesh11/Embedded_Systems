#include"7_SEGMENT.h"

#define r1 RB0
#define r2 RB1
#define r3 RB2
#define r4 RB3
#define c1 RB4
#define c2 RB5
#define c3 RB6
#define c4 RB7

void keypad();
void row1();
void row2();
void row3();
void row4();

void keypad()
{
    row1();
    row2();
    row3();
    row4();
}

void row1()
{
    c1=c2=c3=c4=1;
    r2=r3=r4=1;
    r1=0;
    if(c1==r1)    {        seven = ca[1]  ;        while(c1==r1);    }
    else if(c2==r1)    {        seven = ca[2]  ;        while(c2==r1);    }
    else if(c3==r1)    {        seven = ca[3]  ;        while(c3==r1);    }
    else if(c4==r1)    {        seven = ca[10]  ;        while(c4==r1);    }
}

void row2()
{
    c1=c2=c3=c4=1;
    r3=r4=r1=1;
    r2=0;
    if(c1==r2)    {        seven = ca[4]  ;        while(c1==r2);    }
    else if(c2==r2)    {        seven = ca[5]  ;        while(c2==r2);    }
    else if(c3==r2)    {        seven = ca[6]  ;        while(c3==r2);    }
    else if(c4==r2)    {        seven = ca[11]  ;        while(c4==r2);    }
}

void row3()
{
    c1=c2=c3=c4=1;
    r4=r1=r2=1;
    r3=0;
    if(c1==r3)    {        seven = ca[7]  ;        while(c1==r3);    }
    else if(c2==r3)    {        seven = ca[8]  ;        while(c2==r3);    }
    else if(c3==r3)    {        seven = ca[9]  ;        while(c3==r3);    }
    else if(c4==r3)    {        seven = ca[12]  ;        while(c4==r3);    }
}

void row4()
{
    c1=c2=c3=c4=1;
    r1=r2=r3=1;
    r4=0;
    if(c1==r4)    {        seven = ca[13]  ;        while(c1==r4);    }
    else if(c2==r4)    {        seven = ca[0]  ;        while(c2==r4);    }
    else if(c3==r4)    {        seven = ca[14]  ;        while(c3==r4);    }
    else if(c4==r4)    {        seven = ca[15]  ;        while(c4==r4);    }
}


