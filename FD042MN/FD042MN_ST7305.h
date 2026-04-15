#ifndef _FD042MN_ST7305_h_
#define _FD042MN_ST7305_h_

#include <SPI.h>
#include <Arduino.h>

#define ST7305_WIDTH    300
#define ST7305_HEIGHT   400


//图像
void  sendFrameBuffer(void);

//设置io
void ST7305_io(int8_t SDA,int8_t SCK,int8_t DC,int8_t RST,int8_t CS,int8_t TE);//ok

//spi初始化
void spi_initial(bool i,int32_t freq);

//屏幕初始化  可以直接使用设置帧率初始化
void LCD_initial(void);//屏幕初始化 0.25-2hz使用 
void LCD_initial_fast(void);//屏幕初始化  4-32hz使用

//清屏
void brush_black(void);//全刷黑
void brush_white(void);//全刷白

//设置刷新速度 最高32hz  0=0.25，1，2，4，8，16，32
void set_up_fps(int8_t hz);

//低功耗模式 设置成最低速度
void low_power_waste(void);

//休眠设置
void sleep(void);//休眠
void sleep_off(bool seep);//取消休眠
void se_rst(void);//软件复位


//反色显示
void LCD_Invertedcolor(bool col);

//显示打开关闭
void LCD_display_on(bool dis);

//传输图像数据，
void LCD_display(const unsigned char *datas);

//传输图像数据，处理后并刷新
void LCD_display_dispose(const unsigned char *datas);

//防撕裂端口使能
void earing_Effect_OFF(void);//关闭撕裂控制线
void earing_Effect_ON(void);//打开设置撕裂控制线 
void earing_Effect_ON(bool i);//打开撕裂控制线 ，有2个模式
bool effect_te(void);//撕裂线端口状态


//其他
void st730_5Automatic_shutdown(bool i);//禁用启用自动关机  默认0
void st7305_eliminate_ram(bool i);//启用ram清楚  默认1

void spi_comm(uint8_t cmd);//spi传输指令
void spi_data(uint8_t data); //spi传输数据
void spi_ndata(uint8_t* data, size_t size);//spi传输size个数据
void LCD_Screen_ALL(const unsigned char *datas);//传输图像数据，并刷新  
void binaryToHex(uint8_t a, uint8_t b, uint8_t &c, uint8_t &d);//数据交换处理 


#endif