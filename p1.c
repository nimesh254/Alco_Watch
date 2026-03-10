#include <reg51.h>
#include<stdio.h>
#include<string.h>
#define LCD_data P2
#define ADC_input P0
sbit RS	=	P3^4;
sbit RW	=	P3^3;
sbit EN	=	P3^2;
sbit READ = P3^7;
sbit WRITE = P3^6;
sbit INTR = P3^5;
	
void delay(unsigned int time)
{
	unsigned int i,j;
	for(i=0;i<time;i++)
	for(j=0;j<1275;j++);
}

void LCD_cmd(unsigned char command)
{
  LCD_data = command;
  RS = 0; // Cmd mode
	RW = 0;
	EN = 1;
	delay(50);
	EN = 0;
}

void LCD_data_write(unsigned char Data)
{
  LCD_data = Data;
  RS = 1; // Data mode
	RW = 0;
  EN = 1;
    delay(50);
	EN = 0;
}

void LCD_init()
{
    LCD_cmd(0x38); // 2 lines, 5x7 matrix
    LCD_cmd(0x0E); // Display on, cursor blinking
    LCD_cmd(0x01); // Clear display
    LCD_cmd(0x80); // Move cursor to beginning of first line
}

void LCD_string(unsigned char *str)
{
    unsigned int i = 0;
	while (str[i] != '\0')
	{
		LCD_data_write(str[i]);
		i++;
	}
}

unsigned char ADC_read()
{
    unsigned char result;
    READ = 1;
    WRITE = 0;
    WRITE = 1;
    while(INTR == 1);//wait for ADC to convert single into 8 bits data_
    READ = 0;
    result = ADC_input; 
    WRITE = 0;	
    return result;
}

void InitSerial(){
	TMOD = 0x20;//8 bits auto_ reload mode
	TH1=0xFD; //9600 bond rate
	SCON=0x50;//1 bit_ start,stop,8 bits data_
	TR1=1; 
}

void gsm_delay()
{
  unsigned int gsm_del;
  for(gsm_del=0;gsm_del<=50000;gsm_del++);//40 milisecond 
}

void tx(unsigned char send)
{
  SBUF=send;
  while(TI==0);
  TI=0;
}

void tx_str(unsigned char *s)
{
  while(*s)
    tx(*s++);
}

void sms(unsigned char *num1,unsigned char *alcol,unsigned char *msg)
{
  tx_str("AT");
  tx(0x0d);//sends enter
  gsm_delay();

  tx_str("AT+CMGF=1");
  tx(0x0d);
  gsm_delay();

  tx_str("AT+CMGS=");
  tx('"');
  while(*num1)
    tx(*num1++);
		
  tx('"');
  tx(0x0d);
  gsm_delay();
	
	while(*alcol)
    tx(*alcol++);
	
  while(*msg)
    tx(*msg++);
  tx(0x1A);//sends ctrl z
  gsm_delay();
}

void main()
{
    unsigned int ADC_value,skip=0;
		unsigned char sensorValue[10];
		P0 = 0xFF;
		P2 = 0x00;
		LCD_init();
		InitSerial();
		LCD_string("Alcohol Level: ");

    while(1)
    {
			if(skip>5){
				skip=0;
			}
    	ADC_value = ADC_read(); 
			ADC_value = (ADC_value)	*100;	
			
			ADC_value = ADC_value /255;
			sprintf(sensorValue, "%3d", ADC_value);//converts integer to string
			LCD_cmd(0xC0); 
			strcat(sensorValue," %");
      LCD_string(&sensorValue );
			if(skip==0){
				if(ADC_value>52){
					sms("9866254143" , &sensorValue , " Alcohol Consumption");//sms message
				}
			}
			skip++;
       delay(20);
    }
}