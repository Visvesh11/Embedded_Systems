#define _XTAL_FREQ 20000000

float result, voltage;
char result1[50];
void ADC_init();
void ADC_start();

void ADC_init()
{
    TRISA = 0X01;
    ADCON0      = 0X81;// 1000 0001
    ADCON1      = 0X80;// 1000 0000
}

void ADC_start()
{
    GO_DONE = 1;
    while(GO_DONE == 1);
    result  = ADRESL | (ADRESH << 8) ;
    //voltage = (result/1024.0)*5.0;
    sprintf(result1,"%04u",(int)result);
    show(result1);
}

// f e d c b a 9 8 7 6 5 4 3 2 1 0
// 0 0 0 0 0 0 0 0
