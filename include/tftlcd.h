#ifndef TFTLCD_H
#define TFTLCD_H

#include "tft_gfx.h"
#include "tft_image.h"
#include "tft_text.h"

typedef struct _tftlcd_data {
    tft_u16_t width;
    tft_u16_t height;
    tft_u16_t id;
    tft_u8_t dir;
} _tftlcd_data;

extern _tftlcd_data tftlcd_data;
extern tft_u16_t FRONT_COLOR;
extern tft_u16_t BACK_COLOR;

extern const tft_u8_t TFT_CODE ascii_1206[95][12];
extern const tft_u8_t TFT_CODE ascii_1608[95][16];
extern const tft_u8_t TFT_CODE ascii_2412[95][36];

struct Cn32CharTypeDef {
    unsigned char Index[2];
    unsigned char Msk[116];
};

extern const struct Cn32CharTypeDef TFT_CODE CnChar32x29[];

/* 兼容旧工程的命令写接口。 */
void LCD_WriteCmd(tft_u16_t command);
/* 兼容旧工程的数据写接口。 */
void LCD_WriteData(tft_u16_t data_value);
/* 兼容旧工程的寄存器写接口。 */
void LCD_WriteCmdData(tft_u16_t command, tft_u16_t data_value);
/* 兼容旧工程的颜色写接口。 */
void LCD_WriteData_Color(tft_u16_t color_value);
/* 初始化当前选中的 TFT 面板。 */
void TFTLCD_Init(void);
/* 设置旧工程使用的显示方向。 */
void LCD_Display_Dir(tft_u8_t direction);
/* 设置旧工程使用的窗口。 */
void LCD_Set_Window(tft_u16_t sx, tft_u16_t sy, tft_u16_t ex, tft_u16_t ey);
/* 清屏。 */
void LCD_Clear(tft_u16_t color_value);
/* 填充矩形。 */
void LCD_Fill(tft_u16_t x0, tft_u16_t y0, tft_u16_t x1, tft_u16_t y1, tft_u16_t color_value);
/* 颜色数组填充。 */
void LCD_Color_Fill(tft_u16_t sx, tft_u16_t sy, tft_u16_t ex, tft_u16_t ey, tft_u16_t *color_buffer);
/* 使用当前前景色画点。 */
void LCD_DrawPoint(tft_u16_t x, tft_u16_t y);
/* 使用指定颜色画点。 */
void LCD_DrawFRONT_COLOR(tft_u16_t x, tft_u16_t y, tft_u16_t color_value);
/* 画一个 2x2 大点。 */
void LCD_DrawBigPoint(tft_u16_t x, tft_u16_t y, tft_u16_t color_value);
/* 读取像素。 */
tft_u16_t LCD_ReadPoint(tft_u16_t x, tft_u16_t y);
/* 画线。 */
void LCD_DrawLine(tft_u16_t x1, tft_u16_t y1, tft_u16_t x2, tft_u16_t y2);
/* 画指定颜色的线。 */
void LCD_DrawLine_Color(tft_u16_t x1, tft_u16_t y1, tft_u16_t x2, tft_u16_t y2, tft_u16_t color_value);
/* 画十字标记。 */
void LCD_DrowSign(tft_u16_t x, tft_u16_t y, tft_u16_t color_value);
/* 画矩形边框。 */
void LCD_DrawRectangle(tft_u16_t x1, tft_u16_t y1, tft_u16_t x2, tft_u16_t y2);
/* 画圆。 */
void LCD_Draw_Circle(tft_u16_t x0, tft_u16_t y0, tft_u8_t radius);
/* 显示单字符。 */
void LCD_ShowChar(tft_u16_t x, tft_u16_t y, tft_u8_t character, tft_u8_t size, tft_u8_t mode);
/* 显示数字。 */
void LCD_ShowNum(tft_u16_t x, tft_u16_t y, tft_u32_t number, tft_u8_t len, tft_u8_t size);
/* 显示可补零数字。 */
void LCD_ShowxNum(tft_u16_t x, tft_u16_t y, tft_u32_t number, tft_u8_t len, tft_u8_t size, tft_u8_t mode);
/* 显示 ASCII 字符串。 */
void LCD_ShowString(tft_u16_t x, tft_u16_t y, tft_u16_t width, tft_u16_t height, tft_u8_t size, tft_u8_t *text);
/* 显示旧工程内置汉字。 */
void LCD_ShowFontHZ(tft_u16_t x, tft_u16_t y, tft_u8_t *text);
/* 显示 RGB565 图片。 */
void LCD_ShowPicture(tft_u16_t x, tft_u16_t y, tft_u16_t width, tft_u16_t height, tft_u8_t *picture_data);

#endif

