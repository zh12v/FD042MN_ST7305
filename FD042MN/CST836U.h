#ifndef _CST836U_h_
#define _CST836U_h_

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_I2CDevice.h>

#define Touch_address  0x15   //设备地址

#define Touch_RST   0  //复位状态

#define  enter_Prox_state   0xB001//进入接近模式寄存器+指令  同手套模式
#define  retreat_Prox_state   0xB000//退出接近模式寄存器+指令

#define  Gesture_mode     0xD3//读取手势寄存器

#define  enter_Gesture    0xD001//进入手势模式寄存器+指令
#define  retreat_Gesture  0xD000//退出手势模式寄存器+指令

#define  Proximity_ID   0x01  //接近状态寄存器  0x00为无 0xc0为远离 0xe0为接近

#define deepsleep 0xA503    //休眠寄存器+指令


//工程模式
#define mode       0x00   //模式寄存器

#define NOMAL      0x00   //默认模式
#define DBG_IDAC   0x04
#define DBG_POS    0xE0
#define DBG_RAW    0xE6
#define DBG_SIG    0x07

#define  fw_version    0xA5//固件版本号寄存器 2字节
#define  module_ID     0xA8//模组ID寄存器 1字节
#define  chip_type     0xAA//芯片型号寄存器 2字节


/*
02为触摸手指数量  测量2手指时候不在在同一区域，
一个半长区域不能同时测量2个手指，测量2个手指只能一个在左长半屏，一个在又半屏
03高4位为x的
*/
//初始化io
void Touch_IO_initial(uint8_t SDA,uint8_t SCL,uint8_t RST,uint16_t begin);
//检测触摸设备是否有效（检测到返回1，未检测到返回0）
bool Touch_testing();
/*
//设置触摸方向
bool Touch_direction(uint8_t direc);
//触摸镜像设置
bool Touch_mirrorimage(uint8_t mirror);
*/
//2指触摸获取 同单触摸
void Touch_coordinate(uint8_t *state,uint8_t *event_flg, uint16_t *x1, uint16_t *y1,uint8_t *event_flg_2,uint16_t *x2, uint16_t *y2);

//当前触摸位置和触摸状态，state为触摸状态，0为无触摸，1为一个触摸，2为2触摸,f0为读取失败，不建议使用,event_flg为标志位 01为触摸开始 11为触摸持续 10为触摸结束 00为无触摸状态
void Touch_coordinate(uint8_t *state,uint8_t *event_flg ,uint16_t *x, uint16_t *y);

//进入休眠模式 0为进入休眠，1为复位，退出休眠
void Touch_sleep(bool z);

//进入退出接近模式寄存器+指令  同手套模式 灵敏模式
void Touch_Prox_state(bool z);

//注释掉的为暂不可用
//进入退出手势模式
//void Touch_gesture(bool pattern);
//获取手势id
//uint8_t Touch_gesture_ID();
//设置模式，进入工厂模式 0为用户默认模式 不使用
//void Touch_DEBUG_pattern(uint8_t z);

//读触摸屏幕状模式    返回1字节
uint8_t Touch_mode();
//设置成用户模式  复位也可以重置成正常用户模
//void Touch_mode_normal();式

//读芯片型号  返回2字节
uint16_t Touch_chip_type();
//读芯片版本号   返回2字节
uint16_t Touch_fw_version();
//读芯片ID    返回1字节
uint8_t Touch_module_ID();


//内部函数
//void Touch_whole_data();//读取触摸所有数据，共16字节，第16字节为0读取失败
//void readI2CByte(uint8_t registerAddress, uint8_t*data,bool*dat);//读取指定寄存器地址里面一个字节,data为读出数据，dat为读取是否成功
//void writeRegister(uint8_t reg, uint8_t data);// 往指定寄存器地址写入一个字节的数据



#endif