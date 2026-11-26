#include <LPC17xx.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#define LCD_ADDR 0x27
void delay(unsigned long int x)
{
    unsigned long int i;
    for (i = 0; i < x; i++);
}
void uart0_init();
void uart1_init();
void lcd_write(unsigned char ch, unsigned char rs);
void i2c_start(void);
void i2c_stop(void);
void i2c_write(unsigned char data);
void i2c_init(void);

int main()
{
  unsigned char str[100],ch,k,str4[20],str5[100];
	unsigned char cmd[]={0x33,0x32,0x28,0x0E,0x01,0X06,0x80};
	unsigned char str3[]="lati:";
	unsigned char str2[]="longi:";
	unsigned long int i,j;
	float shi;
	SystemInit();
	i2c_init();
	LPC_SC -> PCONP|=0x00;
	LPC_PINCON -> PINSEL0 |=(5<<4);
	LPC_PINCON -> PINSEL4 |=(10<<0);
	//uart0_init();
	uart1_init();
	while(1)
	{ 
			while( (LPC_UART1 -> LSR & 0x01) != 0x01) 
      {
			}
			ch=LPC_UART1 -> RBR;
			if(ch=='$')
			{
				for(i=1;i<6;i++)
				{
					while((LPC_UART1-> LSR&0X01)!=0x01);
						str[i]=LPC_UART1 -> RBR;
				}
				str[0]='$';
				if(str[3]=='R')//to check if the frame is GPRMC(since the 4bit i.e str[3] warries for every NMEA command,so i check only the str[3])and to check str[14] if its a or b
					{
						i=6;
						
				do{
    while((LPC_UART1->LSR & 0x01) != 0x01);
    ch = LPC_UART1->RBR;
    str[i] = ch;
    i++;
}while(ch != '\n' && i < 99);
				for(i=0;i<7;i++)
    {
        lcd_write(cmd[i],0);  
        delay(0x5000);
    }

				
				for(i=0;i<6;i++)
				{
					lcd_write(str3[i],1);
				}
				  for(k=20;k<31;k++)
					{
						lcd_write(str[k],1);
					}
						lcd_write(0xC0,0);
					for(i=0;i<7;i++)
					{
						lcd_write(str2[i],1);
					}
					for(k=32;k<44;k++)
					{
						lcd_write(str[k],1);
					}
					lcd_write(0x01,0);
					for(k=45;k<49;k++)//TO TAKE THE SPEED WHICH IS IN KNOTS
					{
						lcd_write(str[k],1);
					}
					//str5[4] = '\0';
						/*shi=atof((char *)str5);
						shi=shi*1.852;//KNOTS TO KMPH
					sprintf((char *)str4, "%.9f", shi);*/
					/*for(k=0;k<10;k++)
					{
					lcd_write(str4[k],1);
					}*/
					delay(0x100);
					lcd_write(0x01,0);
						/*while((LPC_UART0->LSR & 0x20) != 0x20);
						LPC_UART0->THR = '\r';
						while((LPC_UART0->LSR & 0x20) != 0x20);
						LPC_UART0->THR = '\n';*/
				}
			}
					
}
}
	void uart0_init()
	{
		LPC_UART0 -> LCR = 0x83;
		LPC_UART0 -> DLM= 0x00;
	  LPC_UART0 -> DLL= 0x75;
		LPC_UART0 -> FDR= 0x10;
		LPC_UART0 -> LCR =0x03;
	}
	void uart1_init()
	{
		LPC_UART1 -> LCR = 0x83;
		LPC_UART1 -> DLM= 0x00;
	  LPC_UART1 -> DLL= 0x75;
		LPC_UART1 -> FDR= 0x10;
		LPC_UART1 -> LCR =0x03;
	}

void i2c_init(void)
{
    LPC_SC->PCONP |= 0x00000080;      //power control for I2C0 is 7th pin //1000 0000       

    LPC_PINCON->PINSEL1 = 0x01400000;  //01 for mux to be select SDA &SCL in P0.27 and 28
	
			//data rate and duty cycle for standard freq 100KHz and 18Mhz for cpu
	
    LPC_I2C0->I2SCLH = 0x0000005A;          // SCL High time (90) for 100khz standard mode
    LPC_I2C0->I2SCLL = 0x0000005A;          // SCL Low time  (90) for 100khz standard mode
    LPC_I2C0->I2CONSET = 0x00000040;        // I2EN = 1 (Enable I2C)  //6th bit is fo enabling i2c interface
}


void i2c_start(void)
{
    LPC_I2C0->I2CONSET = 0x00000020;        // Set START bit  i.e., 5th bit
	  while(LPC_I2C0->I2STAT != 0x08)  // Wait for START transmitted //after start & interupt(SI)bit set on I2CONSET,status code is 0x08
		{
		}
    LPC_I2C0->I2CONCLR = 0x00000028;        // Clear SI //3rd bit is SI and 5th bit is START bit
}


void i2c_stop(void)
{
    LPC_I2C0->I2CONSET = 0x00000010;        // STOP bit   //4th bit is STOP bit 0001 0000
    LPC_I2C0->I2CONCLR = 0x00000008;        // Clear SI
}


void i2c_write(unsigned char data)
{
    LPC_I2C0->I2DAT = data;                 // Load data into I2DAT
    LPC_I2C0->I2CONCLR = 0x00000008;        // Clear SI i.e.,3rd bit gor interupt clear bit
    while((LPC_I2C0->I2CONSET & 0x00000008) == 0); // Wait till SI set  i.e., 3rd bit is inteript flag
}


void lcd_write(unsigned char ch, unsigned char rs)
{
    unsigned char high_nib, low_nib;
    unsigned char data;

    high_nib = ch & 0xF0;              // Upper nibble
    low_nib = (ch << 4) & 0xF0;        // Lower nibble

    // Send upper nibble first
    data = high_nib | (rs ? 0x01 : 0x00) | 0x08;   // 11th bit is RS in chosen ARM 
    i2c_start();
    i2c_write(LCD_ADDR << 1);          // Slave address + write //when left shifted lsb is 0 which is write operation
    i2c_write(data | 0x04);            // EN = 1   //13th bit is EN in chosen ARm
	  delay(0x5000);
    i2c_write(data & ~0x04);           // EN = 0
		delay(0x50000);
    i2c_stop();

    // Send lower nibble
    data = low_nib | (rs ? 0x01 : 0x00) | 0x08;   
    i2c_start();
    i2c_write(LCD_ADDR << 1);          // Slave address + write
    i2c_write(data | 0x04);            // EN = 1
		delay(0x5000);
    i2c_write(data & ~0x04);           // EN = 0
		delay(0x50000);
    i2c_stop();

    delay(0x300);
}
