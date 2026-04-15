#include "FD042MN_ST7305.h"

  
  int8_t _sda, _sck, _dc, _rst, _cs,_te;
  volatile uint32_t *_csport, *_dcport;
  volatile uint32_t _cspinmask, _dcpinmask;  


void ST7305_io(int8_t SDA,int8_t SCK,int8_t DC,int8_t RST,int8_t CS,int8_t TE)//设置io
 {

 _sda  = SDA;
 _sck  = SCK;
 _dc   = DC;
 _rst  = RST;
 _cs   = CS;
 _te   = TE;
}

//spi初始化
void spi_initial(bool i,int32_t freq)
{

  pinMode(_dc, OUTPUT);
  pinMode(_cs, OUTPUT);
  pinMode(_rst, OUTPUT);
  pinMode(_te, INPUT);
  _csport      = portOutputRegister(digitalPinToPort(_cs));
  _cspinmask   = digitalPinToBitMask(_cs);
  _dcport      = portOutputRegister(digitalPinToPort(_dc));
  _dcpinmask   = digitalPinToBitMask(_dc);
  SPI.begin(_sck, -1, _sda, _cs);
  SPI.beginTransaction(SPISettings(freq, MSBFIRST, SPI_MODE0));

  //LCD_RST_0;
  digitalWrite(_rst, 0);
  delay(100);
  //LCD_RST_1;
  digitalWrite(_rst, 1);
  delay(100);
}

//spi发送个数据
void spi_data(uint8_t data) {
  //digitalWrite(_cs, LOW);
  *_csport &= ~_cspinmask;
  //digitalWrite(_dc, HIGH);
  *_dcport |= _dcpinmask;
  SPI.transfer(data);
  //digitalWrite(_cs, HIGH);
  *_csport |= _cspinmask; 
}

//spi发送个指令
void spi_comm(uint8_t cmd) {
  // digitalWrite(_cs, LOW);
  *_csport &= ~_cspinmask;
  // digitalWrite(_dc, LOW);
  *_dcport &= ~_dcpinmask;
  SPI.transfer(cmd);
  // digitalWrite(_dc, HIGH);
  *_dcport |= _dcpinmask;
  // digitalWrite(_cs, HIGH);
  *_csport |= _cspinmask; 

}

//spi发送多个数据
void spi_ndata(uint8_t* data, size_t size) {
  //digitalWrite(spiCs, LOW); 
  *_csport &= ~_cspinmask;
  SPI.transfer(data, size); 
  //digitalWrite(spiCs, HIGH); 
   *_csport |= _cspinmask; 
}




//全刷黑
void brush_black(void){
  spi_comm(0x2A);////Column Address Setting S61~S182列地址设置S61~S182

     spi_data(0x12);
     spi_data(0x2a);    
     spi_comm(0x2B);////Row Address Setting G1~G250
     spi_data(0x00);
     spi_data(0xc7); 
     spi_comm(0x2C);////Column Address Setting S61~S182

  for (int i = 0; i < 400*300/8; i++) {
    spi_data(0xff);
  }
}

//全刷白
void brush_white(void){
   spi_comm(0x2A);////Column Address Setting S61~S182列地址设置S61~S182

     spi_data(0x12);
     spi_data(0x2a);    
     spi_comm(0x2B);////Row Address Setting G1~G250
     spi_data(0x00);
     spi_data(0xc7); 
     spi_comm(0x2C);////Column Address Setting S61~S182

  for (int i = 0; i < 400*300/8; i++) {
    spi_data(0x00);
  }

}

//反色显示
void LCD_Invertedcolor(bool col){
    if(col){
        spi_comm(0x21); // 显示反转开启
    }else{
        spi_comm(0x20); // 显示反转关闭
    }

}



//显示打开关闭
void LCD_display_on(bool dis){
    if(dis){
        spi_comm(0x28); // 显示开启
    }else{
        spi_comm(0x29); // 显示关闭
    }
}

//传输图像数据，处理后并刷新
void LCD_Screen_ALL(const unsigned char *datas) {

   bool shuaxietingzhi=0;
   spi_comm(0x3A);//Data Format Select 4 write for 24 bit
     spi_data(0x11);
	 spi_comm(0x2A);////Column Address Setting S61~S182列地址设置S61~S182

     spi_data(0x12);
     spi_data(0x2a);    
     spi_comm(0x2B);////Row Address Setting G1~G250
     spi_data(0x00);
     spi_data(0xc7); 
	
     spi_comm(0x2C);////Column Address Setting S61~S182
	// Delay_Xms(255);   // Delay 1ms
     if(shuaxietingzhi==1){spi_comm(0x28);}
   // spi_comm(0x2C); //// Column Address

	  // D/C#   0:command  1:data

  digitalWrite(_cs, 1);
  digitalWrite(_cs, 0);
  digitalWrite(_dc, 1);

    uint8_t *g_pic = NULL;
    g_pic = (uint8_t *)datas;
    int temp_1; // 提取第1行图像数组
    int temp_2; // 提取第二行图像数组

    int a, b, c, d;

    for (int i_1 = 0; i_1 < 200; i_1++) // 行循环，200行
    {
    b=0;
        for (int i_2 = 0; i_2 < 38; i_2++) // 列循环，共300列，图片一字节8个像素，屏幕1字节8个像素，分布2*4
        {
            temp_1 = g_pic[((a * 76) + b)];
            temp_2 = g_pic[((a  * 76)+38 + b)];
    uint8_t xiz1=0,xiz2=0;

  xiz1 |= (temp_1 & 0b10000000) | ((temp_2 & 0b10000000) >> 1);
  xiz1 |= ((temp_1 & 0b01000000) >> 1) | ((temp_2 & 0b01000000) >> 2);
  xiz1 |= ((temp_1 & 0b00100000) >> 2) | ((temp_2 & 0b00100000) >> 3);
  xiz1 |= ((temp_1 & 0b00010000) >> 3) | ((temp_2 & 0b00010000) >> 4);

  // 处理 xiz2
  xiz2 |= ((temp_1 & 0b00001000) << 4) | ((temp_2 & 0b00001000) << 3);
  xiz2 |= ((temp_1 & 0b00000100) << 3) | ((temp_2 & 0b00000100) << 2);
  xiz2 |= ((temp_1 & 0b00000010) << 2) | ((temp_2 & 0b00000010) << 1);
  xiz2 |= ((temp_1 & 0b00000001) << 1) | (temp_2 & 0b00000001);

  SPI.transfer(xiz1);
  if(!(b ==37 )){
  SPI.transfer(xiz2);
    }

            b = b + 1;
        }
      
        a = a + 1;
    }

   digitalWrite(_cs, 1);


   if(shuaxietingzhi==1) {spi_comm(0x29);}
}


//传输图像数据，不处理并刷新
void LCD_display(const unsigned char *datas){


     spi_comm(0x3A);//Data Format Select 4 write for 24 bit
     spi_data(0x11);
  	 spi_comm(0x2A);////Column Address Setting S61~S182列地址设置S61~S182

     spi_data(0x12);
     spi_data(0x2a);    
     spi_comm(0x2B);////Row Address Setting G1~G250
     spi_data(0x00);
     spi_data(0xc7); 
	
     spi_comm(0x2C);////Column Address Setting S61~S182
 

	  // D/C#   0:command  1:data

  digitalWrite(_cs, 1);
  digitalWrite(_cs, 0);
  digitalWrite(_dc, 1);

    for (int i = 0; i < 400*300/8; i++) // 行循环，200行
    {

      SPI.transfer(~datas[i+1]);

    }
 

   digitalWrite(_cs, 1);



}

//传输图像数据，处理后并刷新
void LCD_display_dispose(const unsigned char *datas){


    spi_comm(0x3A);//Data Format Select 4 write for 24 bit
      spi_data(0x11);
	  spi_comm(0x2A);////Column Address Setting S61~S182列地址设置S61~S182

     spi_data(0x12);
     spi_data(0x2a);    
     spi_comm(0x2B);////Row Address Setting G1~G250
     spi_data(0x00);
     spi_data(0xc7); 
	
     spi_comm(0x2C);////Column Address Setting S61~S182

    //delay(1);

  digitalWrite(_cs, 0);
  digitalWrite(_dc, 1);

    uint8_t *g_pic = NULL;
    g_pic = (uint8_t *)datas;
    int temp_1; // 提取第1行图像数组
    int temp_2; // 提取第二行图像数组

    int a, b, c, d;

    for (int i_1 = 0; i_1 < 200; i_1++) // 行循环，200行
    {
    b=0;
        for (int i_2 = 0; i_2 < 38; i_2++) // 列循环，共300列，图片一字节8个像素，屏幕1字节8个像素，分布2*4
        {
            temp_1 = g_pic[((a * 76) + b)];
            temp_2 = g_pic[((a  * 76)+38 + b)];
    uint8_t xiz1=0,xiz2=0;

  xiz1 |= (temp_1 & 0b10000000) | ((temp_2 & 0b10000000) >> 1);
  xiz1 |= ((temp_1 & 0b01000000) >> 1) | ((temp_2 & 0b01000000) >> 2);
  xiz1 |= ((temp_1 & 0b00100000) >> 2) | ((temp_2 & 0b00100000) >> 3);
  xiz1 |= ((temp_1 & 0b00010000) >> 3) | ((temp_2 & 0b00010000) >> 4);

  // 处理 xiz2
  xiz2 |= ((temp_1 & 0b00001000) << 4) | ((temp_2 & 0b00001000) << 3);
  xiz2 |= ((temp_1 & 0b00000100) << 3) | ((temp_2 & 0b00000100) << 2);
  xiz2 |= ((temp_1 & 0b00000010) << 2) | ((temp_2 & 0b00000010) << 1);
  xiz2 |= ((temp_1 & 0b00000001) << 1) | (temp_2 & 0b00000001);

  SPI.transfer(~xiz1);
  if(!(b ==37 )){
  SPI.transfer(~xiz2);
    }

            b = b + 1;
        }
      
        a = a + 1;
    }

   digitalWrite(_cs, 1);


}


//休眠 使用初始化可重新唤醒
void sleep(bool seep){
  if(seep){spi_comm(0x10);}else{spi_comm(0x11);}
   delay(10);
}

//低功耗模式 设置成最低速度
void low_power_waste(void){
   set_up_fps(0);

}

//禁用启用自动关机  默认0
void st730_5Automatic_shutdown(bool i){
    spi_comm(0xD0);
   if(i){spi_data(0xff);}else{spi_data(0x00);}
}

//启用ram清楚  默认1
void st7305_eliminate_ram(bool i){
    spi_comm(0xDD);
   if(i){spi_data(0xCF);}else{spi_data(0x4F);}
}


//关闭撕裂控制线
void earing_Effect_OFF(void){
  spi_comm(0x34);
}

//打开撕裂控制线 
void earing_Effect_ON(bool i){
  spi_comm(0x35);
   if(i){spi_data(0x01);}else{spi_data(0x00);}

}

//打开设置撕裂控制线 
void earing_Effect_ON(void){
spi_comm(0x35);
spi_data(0x01);
delay(1);
/*
spi_comm(0x44);
spi_data(0x01);
spi_data(0x00);
*/
}

//撕裂线端口状态
bool effect_te(void){

   return digitalRead(_te);

}

//设置刷新速度 最高32hz  0=0.25，1，2，4，8，16，32
void set_up_fps(int8_t hz){

   switch(hz){
   case 0:
   LCD_initial();
     spi_comm(0x39); 
     spi_comm(0xB2); 
     spi_data(0x00); 
   break;
   case 1:
   LCD_initial();
    spi_comm(0x39); 
    spi_comm(0xB2); 
    spi_data(0x02); 
   break;
   case 2:
   LCD_initial();
     spi_comm(0x39); 
     spi_comm(0xB2); 
     spi_data(0x03); 
   break;
   case 4:
   LCD_initial_fast();
     spi_comm(0x39); 
     spi_comm(0xB2); 
     spi_data(0x04); 
   break;
   case 8:
   LCD_initial_fast();
    spi_comm(0x39); 
    spi_comm(0xB2); 
    spi_data(0x05); 
   break;
   case 16:
   LCD_initial_fast();
    spi_comm(0x38); 
    spi_comm(0xB2); 
    spi_data(0x00); 
   break;
   case 32:
   LCD_initial_fast();
    spi_comm(0x38); 
    spi_comm(0xB2); 
    spi_data(0x01);
   break;
 }
 delay(1);
}

//休眠 使用初始化可重新唤醒
void sleep(void){
   //0x10进入休眠，0x11退出休眠，0x01软件复位 需要延时处理
      spi_comm(0x10); 
}

//取消休眠
void sleep_off(bool seep){
      spi_comm(0x11); 
}

//软件复位
void se_rst(void){
      spi_comm(0x01); 
}



void LCD_initial_fast(void){
   digitalWrite(_rst, 0);
 // LCD_RST_0;
  delay(10);
 digitalWrite(_rst, 1);
 // LCD_RST_1;
  delay(120);

  // 7305
  spi_comm(0xD6); //NVM Load Control 
   // spi_data(0X13); 
     spi_data(0X17); 
    spi_data(0X02);

  //  spi_comm(0xD1); //Booster Enable 
    //spi_data(0X01); 

  spi_comm(0x44); 
  spi_data(0x09); 
  spi_data(0x00); 

  spi_comm(0xC0); //Gate Voltage Setting 
    spi_data(0X12); //VGH 00:8V  04:10V  08:12V   0E:15V   12:17V
    spi_data(0X0a); //VGL 00:-5V   04:-7V   0A:-10V

    // VLC=3.6V (12/-5)(delta Vp=0.6V)		
    spi_comm(0xC1); //VSHP Setting (4.8V)	
    spi_data(115); //VSHP1 	
    spi_data(0X3E); //VSHP2 	
    spi_data(0X3C); //VSHP3 	
    spi_data(0X3C); //VSHP4	

    spi_comm(0xC2); //VSLP Setting (0.98V)	
    spi_data(0); //VSLP1 	
    spi_data(0X21); //VSLP2 	
    spi_data(0X23); //VSLP3 	
    spi_data(0X23); //VSLP4 	

    spi_comm(0xC4); //VSHN Setting (-3.6V)	
    spi_data(50); //VSHN1	
    spi_data(0X5C); //VSHN2 	
    spi_data(0X5A); //VSHN3 	
    spi_data(0X5A); //VSHN4 	

    spi_comm(0xC5); //VSLN Setting (0.22V)	
    spi_data(50); //VSLN1 	
    spi_data(0X35); //VSLN2 	
    spi_data(0X37); //VSLN3 	
    spi_data(0X37); //VSLN4


    spi_comm(0xD8); //OSC Setting                                                                                                                                                                              
    spi_data(0X80); //Enable OSC, HPM Frame Rate Max = 51hZ
    spi_data(0XE9); 

    //spi_comm(0x39); //LPM
	  spi_comm(0x38); //HPM 

    /*-- HPM=51hz ; LPM=> 0x15=8Hz 0x14=4Hz 0x13=2Hz 0x12=1Hz 0x11=0.5Hz 0x10=0.25Hz---*/
    spi_comm(0xB2); //Frame Rate Control 
    spi_data(0X05); //HPM=51hz ; LPM=1hz 

    spi_comm(0xB3); //Update Period Gate EQ Control in HPM 
    spi_data(0XE5); 
    spi_data(0XF6); 
    spi_data(0X17);
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X71); 

    spi_comm(0xB4); //Update Period Gate EQ Control in LPM 
    spi_data(0X05); //LPM EQ Control 
    spi_data(0X46); 
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X77); 
    spi_data(0X76); 
    spi_data(0X45); 

    spi_comm(0x62); //Gate Timing Control
    spi_data(0X32);
    spi_data(0X03);
    spi_data(0X1F);

    spi_comm(0xB7); //Source EQ Enable 
    spi_data(0X13); 

    spi_comm(0xB0); //Gate Line Setting 
    spi_data(0X64); //200 line = 50 * 4

    spi_comm(0x11); //Sleep out 
    delay(10); 

	spi_comm(0xC7); //Ultra low power code 
	spi_data(0XC1); 
	spi_data(0X41);
	spi_data(0X26); 

    spi_comm(0xC9); //Source Voltage Select  
    spi_data(0X00); //VSHP1; VSLP1 ; VSHN1 ; VSLN1

    spi_comm(0x36); //Memory Data Access Control
    // spi_data(0X00); //Memory Data Access Control: MX=0 ; DO=0 
    spi_data(0b00000100); //MX=1 ; DO=1 
    // spi_data(0X4c); //MX=1 ; DO=1 GS=1

    spi_comm(0x3A); //Data Format Select 
    spi_data(0X11); //10:4write for 24bit ; 11: 3write for 24bit

    spi_comm(0xB9); //Gamma Mode Setting 
    spi_data(0X20); //20: Mono 00:4GS  

    spi_comm(0xB8); //Panel Setting 
    spi_data(0x25); // Panel Setting: 0x29: 1-Dot inversion, Frame inversion, One Line Interlace

    //WRITE RAM 200*200
    spi_comm(0x2A); //Column Address Setting
    spi_data(0X12);
    spi_data(0X2A);

    spi_comm(0x2B); //Row Address Setting
    spi_data(0X00);
    spi_data(0Xc7);
    /*
    spi_comm(0x72); //de-stress off 
    spi_data(0X13);
    */
    spi_comm(0x35); //TE
    spi_data(0X00); //

    spi_comm(0xD0); //Auto power dowb OFF
    // spi_data(0X7F); //Auto power dowb OFF
    spi_data(0XFF); //Auto power dowb ON


    //spi_comm(0x39); //LPM:Low Power Mode ON
    // spi_comm(0x38); //HPM:high Power Mode ON


    spi_comm(0x29); //DISPLAY ON  
    // spi_comm(0x28); //DISPLAY OFF  

    // spi_comm(0x21); //Display Inversion On 
    spi_comm(0x20); //Display Inversion Off 

    spi_comm(0xBB); // Enable Clear RAM
    spi_data(0x4F); // CLR=0 ; Enable Clear RAM,clear RAM to 0





	delay(255);

}








//屏幕初始化
void LCD_initial(void)
{ 

  // LCD_RST_0;
   digitalWrite(_rst, 0);
  delay(10);
  // LCD_RST_1;
   digitalWrite(_rst, 1);
  delay(120);

	spi_comm(0xD6); //NVM Load Control 
	spi_data(0X17); 
	spi_data(0X02);
	 
	spi_comm(0xD1); //Booster Enable 
	spi_data(0X01); 

	spi_comm(0xC0); //Gate Voltage Setting 
	spi_data(0X08); //VGH 00:8V    08:12V   0E:15V
	spi_data(0X02); //VGL 02:-6V   04:-7V   0A:-10V 
				


 // VLC=3.6V (12/-5)(delta Vp=0.32V)		
	spi_comm(0xC1); //VSHP Setting (4.02V)	
	spi_data(0X0B); //VSHP1 	
	spi_data(0X0B); //VSHP2 	
	spi_data(0X0B); //VSHP3 	
	spi_data(0X0B); //VSHP4	
		
	spi_comm(0xC2); //VSLP Setting (0.8V)	
	spi_data(0X23); //VSLP1 	
	spi_data(0X23); //VSLP2 	
	spi_data(0X23); //VSLP3 	
	spi_data(0X23); //VSLP4 	
		
	spi_comm(0xC4); //VSHN Setting (-3.28V)	
	spi_data(0X27); //VSHN1	
	spi_data(0X27); //VSHN2 	
	spi_data(0X27); //VSHN3 	
	spi_data(0X27); //VSHN4 	
		
	spi_comm(0xC5); //VSLN Setting (-0.06V)	
	spi_data(0X35); //VSLN1 	
	spi_data(0X35); //VSLN2 	
	spi_data(0X35); //VSLN3 	
	spi_data(0X35); //VSLN4

 spi_comm(0x39); //LPM
	//spi_comm(0x38); //HPM 

	spi_comm(0xD8); //HPM=32Hz OSC
	spi_data(0XA6); 
	spi_data(0XE9); 

	

	spi_comm(0xB2); //Frame Rate Control 
	spi_data(0X02); //HPM=32hz ; LPM=> 0x15=8Hz 0x14=4Hz 0x13=2Hz 0x12=1Hz

	spi_comm(0xB3); //Update Period Gate EQ Control in HPM 
	spi_data(0XE5); 
	spi_data(0XF6); 
	spi_data(0X05); //HPM EQ Control 
	spi_data(0X46); 
	spi_data(0X77); 
	spi_data(0X77); 
	spi_data(0X77); 
	spi_data(0X77); 
	spi_data(0X76); 
	spi_data(0X45); 

	spi_comm(0xB4); //Update Period Gate EQ Control in LPM 
	spi_data(0X05); //LPM EQ Control 
	spi_data(0X46); 
	spi_data(0X77); 
	spi_data(0X77); 
	spi_data(0X77); 
	spi_data(0X77); 
	spi_data(0X76); 
	spi_data(0X45); 

	spi_comm(0xB7); //Source EQ Enable 
	spi_data(0X13); 

	spi_comm(0xB0); //Gate Line Setting 
	spi_data(0X64); //300X400_MONO 


	spi_comm(0x11); //Sleep out 
	delay(255); 


	spi_comm(0xC7); //Ultra low power code 
	spi_data(0XC1); 
	spi_data(0X41);
	spi_data(0X26); 

	spi_comm(0xC9); //Source Voltage Select  
	spi_data(0X00); //VSHP1; VSLP1 ; VSHN1 ; VSLN1

	spi_comm(0x36); //Memory Data Access Control
	spi_data(0b00000100); //MX=0 ; DO=0 

	spi_comm(0x3A); //Data Format Select 
	spi_data(0X11); //10:4write for 24bit ; 11: 3write for 24bit
	 
	spi_comm(0xB9); //Gamma Mode Setting 
	spi_data(0X20); //20: Mono 00:4GS 

	spi_comm(0xB8); //Panel Setting 
	spi_data(0X25); //Panel Setting Frame inversion   09:column  29:dot   25:dot+one line interval (Current improvement for dot inversion)
 

  //WRITE RAM 300x400_mono
	spi_comm(0x2A); //Column Address Setting S217~S516
	spi_data(0X12); 
	spi_data(0X2A); 
	spi_comm(0x2B); //Row Address Setting G1~G402
	spi_data(0X00); 
	spi_data(0XC7); 


	spi_comm(0xD0); //Auto power down Enable 
	spi_data(0XFF); 



   //	spi_comm(0x35); //TE

	spi_comm(0xD0); //Auto power down
	spi_data(0XFF); //





	spi_comm(0x29); //DISPLAY ON  
	delay(255);

    
}






//图像数据处理
void binaryToHex(uint8_t a, uint8_t b, uint8_t &c, uint8_t &d) {

    c = 0;
    d = 0;

    // 处理二进制值 a 以生成 c
  c |= ((a & 0b10000000) ); //a1
  c |= ((b & 0b10000000) >> 1); //b1
  c |= ((a & 0b01000000) >> 1); //a2
  c |= ((b & 0b01000000) >> 2); //b2
  c |= ((a & 0b00100000) >> 2); //a3
  c |= ((b & 0b00100000) >> 3); //b3
  c |= ((a & 0b00010000) >> 3); //a4
  c |= ((b & 0b00010000) >> 4); //b4

  d |= ((a & 0b00001000) << 4 ); //a5
  d |= ((b & 0b00001000) << 3 ); //b5
  d |= ((a & 0b00000100) << 3 ); //a6
  d |= ((b & 0b00000100) << 2 ); //b6
  d |= ((a & 0b00000010) << 2 ); //a7
  d |= ((b & 0b00000010) << 1 ); //b7
  d |= ((a & 0b00000001) << 1 ); //a8
  d |= ((b & 0b00000001) ); //b8
        return;
}










