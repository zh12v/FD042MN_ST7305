#include "CST836U.h"

#include <Wire.h>

//#define DEBUG  // 定义调试模式

/*
1字节 触摸屏模式状态 
2字节 触摸状态 00无触摸 c0远离 e0接近
3字节 触摸点数
4字节 高2bit为触摸事件，0为从无到有触摸，80为有到有，40为从有到无，低4位x触摸的高11-8位
5字节 触摸7-0bit
6字节 高4bit未知，低4位为y触摸高11-8
7字节 为y触摸7-0bit
8字节 固定00
9字节 固定00
10字节 触摸点数
11字节 高2bit为触摸事件，低4位x2触摸的高11-8位
12字节 x2触摸7-0bit
13字节 高4bit未知，低4位为y2触摸高11-8
14字节 为y2触摸7-0bit
15字节 固定00
16字节 固定00
17字节 有效无效位  0xA5有效  
*/
static uint8_t Touch_data[17]={};  //触摸读取内部原始数据

static uint8_t _RST;//内置数据 触摸复位口

//初始化io
void Touch_IO_initial(uint8_t SDA,uint8_t SCL,uint8_t RST,uint16_t begin){
  Wire.begin(SDA, SCL);   // 初始化 I2C，总线的 SDA 和 SCL 分别为 IO39 和 IO40
  Wire.setClock(begin); // 设置 I2C 时钟频率
  _RST=RST;
 pinMode(_RST, OUTPUT);
   digitalWrite(_RST, ~Touch_RST);  
//digitalWrite(_RST, Touch_RST);
//delay(100);
//digitalWrite(_RST, ~Touch_RST); 

}


//设备检测（可使用返回1，不可使用返回0）
bool Touch_testing(){
  Wire.beginTransmission(Touch_address);
  uint8_t error = Wire.endTransmission();

#ifdef DEBUG
  if (!error == 0) {
    Serial.println("NO");
  } else {
    Serial.println("OK");
  }
  #endif

bool z;
  if (!error == 0){z=0;}else{z=1;}
 return z; 
}




//读取一个字节
void readI2CByte(uint8_t registerAddress, uint8_t*data,bool*dat) {
  Wire.beginTransmission(Touch_address);  // 开始与设备通信
  Wire.write(registerAddress);            // 发送要读取的寄存器地址
  Wire.endTransmission();                 // 结束发送

  Wire.requestFrom(Touch_address, 1);     // 从设备请求读取 1 字节数据
  if (Wire.available()){                 // 检查是否有数据可用
    *data = Wire.read();   //读取修改
*dat=1;

  }else{ *dat=0;}

}

// 往指定寄存器地址写入一个字节的数据
void writeRegister(uint8_t reg, uint8_t data) {
  Wire.beginTransmission(Touch_address);  // 开始与从设备通信
  Wire.write(reg);                      // 发送寄存器地址
  Wire.write(data);                     // 发送要写入的数据
  Wire.endTransmission();               // 结束通信
}


//读取触摸所有数据，共16字节，第16字节为0读取失败
void Touch_whole_data(){
uint8_t  data_a;//存储读取一字节
bool  dat_a;//读取状态
readI2CByte(0x00,&data_a,&dat_a);

#ifdef DEBUG
  Serial.println(dat_a);
  #endif

if(dat_a==1){//判断读取首寄存器模式是否可以读取到数据，如果不能，触摸16字节就返回00
for(int i=0;i<15;i++){
readI2CByte(i,&Touch_data[i],&dat_a);
   }
#ifdef DEBUG
  for (int i = 0; i < 16; i++) {
    // 每个字节都以两位的16进制格式输出
    Serial.print("0x");
    Serial.print(Touch_data[i], HEX);  // 以16进制格式打印
      Serial.print("  ");
  }
  Serial.println(); // 换行
  #endif
  Touch_data[15]=0x01;
 return ; 
}else{Touch_data[15]=0x00;return ;}
}


/*
 *  读取触摸值，支持2指读取
 *  state：0为无触摸，1为一个触摸，2为2触摸,f0为读取失败
 *  event_flg：触摸1标志位，返回 0为触摸开始，1为触摸结束，2为触摸持续
 *  x1：触摸1横向坐标系
 *  y1：触摸1纵向坐标系
 *  event_flg_2：触摸2标志位，返回 0为触摸开始，1为触摸结束，2为触摸持续
 *  x2：触摸2横向坐标系
 *  y2：触摸2纵向坐标系
*/
void Touch_coordinate(uint8_t *state,uint8_t *event_flg, uint16_t *x1, uint16_t *y1,uint8_t *event_flg_2,uint16_t *x2, uint16_t *y2){
 Touch_whole_data();//读取触摸寄存器
 if(Touch_data[15]==0x00){ *state=0xF0;}else{
 *state=Touch_data[2];}//触摸状态

*event_flg=(Touch_data[3]>> 6) & 0x03;//提取触摸标志位


uint8_t XH = Touch_data[3]; // 对应03h
uint8_t XL = Touch_data[4]; // 对应04h
uint8_t YH = Touch_data[5]; // 对应05h
uint8_t YL = Touch_data[6]; // 对应05h
// 提取 X 坐标
*x1 = ((XH & 0x0F) << 8) | XL; // 只取 XH 的低4位，并将其与 XL 合并

// 提取 Y 坐标
*y1 = ((YH & 0x0F) << 8) | YL; // 取 YH 的低4位，和 06h 寄存器的数据合并

if(!(Touch_data[2]==2)){//判断是否有第二个触摸
*x1=0;
*y1=0;
*event_flg_2=0xff;

}else{
  *event_flg_2=(Touch_data[9]>> 6) & 0x03;//提取触摸2标志位
//提取触摸2数组
uint8_t XH_1 = Touch_data[9]; // 对应03h
uint8_t XL_1 = Touch_data[10]; // 对应04h
uint8_t YH_1 = Touch_data[11]; // 对应05h
uint8_t YL_1 = Touch_data[12]; // 对应05h
// 提取 X 坐标
*x2 = ((XH_1 & 0x0F) << 8) | XL_1; // 只取 XH 的低4位，并将其与 XL 合并

// 提取 Y 坐标
*y2 = ((YH_1 & 0x0F) << 8) | YL_1; // 取 YH 的低4位，和 06h 寄存器的数据合并
}

}



//当前触摸位置和触摸状态，state为触摸状态，0为无触摸，1为一个触摸，2为2触摸,f0为读取失败，不建议使用
void Touch_coordinate(uint8_t *state,uint8_t *event_flg ,uint16_t *x, uint16_t *y){
 Touch_whole_data();//读取触摸寄存器
 if(Touch_data[15]==0x00){ *state=0xF0;}else{
 *state=Touch_data[2];}//触摸状态

*event_flg=(Touch_data[3]>> 6) & 0x03;//提取触摸标志位


// 从寄存器 03h, 04h, 05h 读取数据
uint8_t XH = Touch_data[3]; // 对应03h
uint8_t XL = Touch_data[4]; // 对应04h
uint8_t YH = Touch_data[5]; // 对应05h
uint8_t YL = Touch_data[6]; // 对应06h

// 提取 X 坐标
*x = ((XH & 0x0F) << 8) | XL; // 只取 XH 的低4位，并将其与 XL 合并

// 提取 Y 坐标
*y = ((YH & 0x0F) << 8) | YL; // 取 YH 的低4位，和 06h 寄存器的数据合并

}



//进入休眠模式 0为进入休眠，1为复位，退出休眠
void Touch_sleep(bool z){
if(z==0){
uint16_t value = deepsleep; // 示例值
uint8_t command = (value >> 8) & 0xFF; // 高字节
uint8_t data_to = value & 0xFF; // 低字节
writeRegister(command,data_to);
}else{
  digitalWrite(_RST, Touch_RST); 
delay(10);//复位脉冲手册给出5ms
digitalWrite(_RST, ~Touch_RST); 
delay(10);
}
}

//进入退出接近模式寄存器+指令  同手套模式 灵敏模式
void Touch_Prox_state(bool z){
uint16_t value =0;

if(z==1){value=enter_Prox_state;}else{value=retreat_Prox_state;}

uint8_t command = (value >> 8) & 0xFF; // 高字节
uint8_t data_to = value & 0xFF; // 低字节
writeRegister(command,data_to);

}


//读芯片型号  返回2字节
uint16_t Touch_chip_type(){
uint8_t id_1;
uint8_t id_2;
bool nullptr_;
readI2CByte(chip_type,&id_1,&nullptr_);
readI2CByte(chip_type+1,&id_2,&nullptr_);

uint16_t combined = (static_cast<uint16_t>(id_2) << 8) | id_1;
//if(nullptr_==0){return 0xF00F;}
return combined;
}


//读芯片版本号   返回2字节
uint16_t Touch_fw_version(){
uint8_t id_1;
uint8_t id_2;
bool nullptr_;
readI2CByte(fw_version,&id_1,&nullptr_);
readI2CByte(fw_version+1,&id_2,&nullptr_);

uint16_t combined = (static_cast<uint16_t>(id_2) << 8) | id_1;
//if(nullptr_==0){return 0xF00F;}
return combined;
}


//读芯片ID    返回1字节
uint8_t Touch_module_ID(){

uint8_t id_1;
bool nullptr_;
readI2CByte(module_ID,&id_1,&nullptr_);
//if(nullptr_==0){return 0xFF;}
 return id_1;
}


//读触摸屏幕状模式    返回1字节
uint8_t Touch_mode(){

uint8_t dat_;
bool nullptr_;
readI2CByte(mode,&dat_,&nullptr_);
//if(nullptr_==0){return 0xFF;}
 return dat_;

}


/*


void Touch_DEBUG_pattern(uint8_t z){//设置模式 0为用户默认模式 不使用
writeRegister(0x00,z);
}



void Touch_gesture(bool pattern){//进入退出手势模式
uint16_t value =0;

if(pattern==1){value=enter_Gesture;}else{value=retreat_Gesture;}

uint8_t command = (value >> 8) & 0xFF; // 高字节
uint8_t data_to = value & 0xFF; // 低字节
writeRegister(command,data_to);

}

uint8_t Touch_gesture_ID(){//获取手势id

uint8_t id_1;
bool nullptr_;
readI2CByte(Gesture_mode,&id_1,&nullptr_);
if(nullptr_==0){return 0xFF;}
 return id_1;
}
*/
