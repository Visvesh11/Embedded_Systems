
#include <LPC214x.h>
#include "uart0.h"
#include "rtc.h"
#include<stdio.h>

// 01/02/2015 12:12:12
char timeBuffer[20];
void  RtcInit(void) 
{

   ILR = 3;     // Disable 32'768 interrupt
   // 00010001 
   CCR = 0x11;     // Clock enable + 32'767Hz quartz enable
   CIIR = 0x01;     // Interupt every second
   RtcSetTime(YY,MM,DD,HH,MM,SS);
   
   VICVectAddr10 = (unsigned long)rtc0;     // set interrupt vector in 1
   VICVectCntl10 = 0x0000002D;     // use it for RTC Interrupt
   VICIntEnable = 0x00002000;     // Enable RTC Interrupt
}

void RtcSetTime(int year,int month,int date,int hours,int mins,int seconds) 
{
	CCR   = 0x00000002;
	YEAR  = year;
	MONTH = month;
	DOM   = date;
	HOUR  = hours;
	MIN   = mins;
	SEC   = seconds;
	CCR   = 0x00000011;
}


void rtc0(void)__irq
{
  if(ILR&1)
  {
  sprintf(timeBuffer,"%02d/%02d/%04d  %02d:%02d:%02d",DOM,MONTH,YEAR,HOUR,MIN,SEC);
      UART0_SendStr(timeBuffer);
  ILR |= 1;     // Clear interrupt flag
  } 
  VICVectAddr = 0;     // Acknowledge Interrupt

}

