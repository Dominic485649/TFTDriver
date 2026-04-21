#if 1

#include "gui.h"


extern code const unsigned char ascii_1206[95][12];
extern code const unsigned char ascii_1608[95][16];
extern code const unsigned char ascii_2412[95][36];

   

//��ɫת��
//rgb:32λ��ɫ
//����ֵ:16λɫ.
u16 gui_color_chg(u32 rgb)
{
	u16 r,g,b;
	r=rgb>>19;
	g=(rgb>>10)&0x3f;
	b=(rgb>>3)&0x1f;
	return ((r<<11)|(g<<5)|b);   
}
//��rgb332��ɫת��Ϊrgb565.
//rgb332:rgb332��ʽ����
//����ֵ:rgb565��ʽ����.
u16 gui_rgb332torgb565(u16 rgb332)
{
	u16 rgb565=0x18E7;
	rgb565|=(rgb332&0x03)<<3;
	rgb565|=(rgb332&0x1c)<<6;
	rgb565|=(rgb332&0xe0)<<8;
	return rgb565;
}
//m^n����
long gui_pow(u8 m,u8 n)
{
	long result=1;	 
	while(n--)result*=m;    
	return result;
}
//�������Ĳ�ľ���ֵ
u32 gui_disabs(u32 x1,u32 x2)
{
	return x1>x2 ? x1-x2:x2-x1;	    
}   

//////////////////////////ͳһ��׼����//////////////////////////////
//���㺯��
//x0,y0:����
//color:��ɫ
void gui_draw_point(u16 x0,u16 y0,u16 color)
{
	u16 tempcolor=FRONT_COLOR;
	FRONT_COLOR=color;
	LCD_DrawPoint(x0,y0);
	FRONT_COLOR=tempcolor;
}

//��ָ���������alphablend
//x,y,width,height:��������
//color:alphablend����ɫ
//aval:͸����(0~32)
void gui_alphablend_area(u16 x,u16 y,u16 width,u16 height,u16 color,u8 aval)
{
	u16 i,j;
	u16 tempcolor;
	for(i=0;i<width;i++)
	{
		for(j=0;j<height;j++)
		{
			tempcolor=LCD_ReadPoint(x+i,y+j);
			tempcolor=gui_alpha_blend565(tempcolor,color,aval);
			LCD_DrawFRONT_COLOR(x+i,y+j,tempcolor);
		}
	}
}

//����㺯��
//x0,y0:����
//color:��ɫ
//��(x0,y0)Ϊ����,��һ��9����Ĵ��
void gui_draw_bigpoint(u16 x0,u16 y0,u16 color)
{
	u16 i,j;
	u16 x,y;				    
	if(x0>=1)x=x0-1;
	else x=x0;
	if(y0>=1)y=y0-1;
	else y=y0;
	for(i=y;i<y0+2;i++)
	{
		for(j=x;j<x0+2;j++)LCD_DrawFRONT_COLOR(j,i,color);
	}  						   
}
//��������
//x0,y0:��� x1,y1:�յ�
//color:��ɫ
void gui_draw_line(u16 x0,u16 y0,u16 x1,u16 y1,u16 color)
{
	u16 t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance; 
	int incx,incy,uRow,uCol; 

	delta_x=x1-x0; //������������ 
	delta_y=y1-y0; 
	uRow=x0; 
	uCol=y0; 
	if(delta_x>0)incx=1; //���õ������� 
	else if(delta_x==0)incx=0;//��ֱ�� 
	else {incx=-1;delta_x=-delta_x;} 
	if(delta_y>0)incy=1; 
	else if(delta_y==0)incy=0;//ˮƽ�� 
	else{incy=-1;delta_y=-delta_y;} 
	if( delta_x>delta_y)distance=delta_x; //ѡȡ�������������� 
	else distance=delta_y; 
	for(t=0;t<=distance+1;t++ )//������� 
	{  
		LCD_DrawFRONT_COLOR(uRow,uCol,color);//���� 
		xerr+=delta_x ; 
		yerr+=delta_y ; 
		if(xerr>distance) 
		{ 
			xerr-=distance; 
			uRow+=incx; 
		} 
		if(yerr>distance) 
		{ 
			yerr-=distance; 
			uCol+=incy; 
		} 
	} 				 
}
//��һ������(����0)
//(x1,y1),(x2,y2):��������ֹ����
//size�������Ĵ�ϸ�̶�
//color����������ɫ
void gui_draw_bline(u16 x1, u16 y1, u16 x2, u16 y2,u8 size,u16 color)
{
	u16 t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance; 
	int incx,incy,uRow,uCol; 
	if(x1<size|| x2<size||y1<size|| y2<size)return;
	if(size==0){LCD_DrawFRONT_COLOR(x1,y1,color);return;} 
	delta_x=x2-x1; //������������ 
	delta_y=y2-y1; 
	uRow=x1; 
	uCol=y1; 
	if(delta_x>0)incx=1; //���õ������� 
	else if(delta_x==0)incx=0;//��ֱ�� 
	else {incx=-1;delta_x=-delta_x;} 
	if(delta_y>0)incy=1; 
	else if(delta_y==0)incy=0;//ˮƽ�� 
	else{incy=-1;delta_y=-delta_y;} 
	if( delta_x>delta_y)distance=delta_x; //ѡȡ�������������� 
	else distance=delta_y; 
	for(t=0;t<=distance+1;t++ )//������� 
	{  
		gui_fill_circle(uRow,uCol,size,color);//���� 
		xerr+=delta_x ; 
		yerr+=delta_y ; 
		if(xerr>distance){xerr-=distance;uRow+=incx;}  
		if(yerr>distance){yerr-=distance;uCol+=incy;}
	}  
} 

//��һ������(����1)
//x0,y0:��� x1,y1:�յ�
//size:�ߴ�ϸ,��֧��:0~2.
//color:��ɫ
void gui_draw_bline1(u16 x0,u16 y0,u16 x1,u16 y1,u8 size,u16 color)
{
	u16 t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance; 
	int incx,incy,uRow,uCol; 

	delta_x=x1-x0; //������������ 
	delta_y=y1-y0; 
	uRow=x0; 
	uCol=y0; 
	if(delta_x>0)incx=1; //���õ������� 
	else if(delta_x==0)incx=0;//��ֱ�� 
	else {incx=-1;delta_x=-delta_x;} 
	if(delta_y>0)incy=1; 
	else if(delta_y==0)incy=0;//ˮƽ�� 
	else{incy=-1;delta_y=-delta_y;} 
	if( delta_x>delta_y)distance=delta_x; //ѡȡ�������������� 
	else distance=delta_y; 
	for(t=0;t<=distance+1;t++ )//������� 
	{  
		if(size==0)LCD_DrawFRONT_COLOR(uRow,uCol,color);//���� 
		if(size==1)
		{
			LCD_DrawFRONT_COLOR(uRow,uCol,color);//���� 
			LCD_DrawFRONT_COLOR(uRow+1,uCol,color);//���� 
			LCD_DrawFRONT_COLOR(uRow,uCol+1,color);//���� 
			LCD_DrawFRONT_COLOR(uRow+1,uCol+1,color);//���� 
		}
		if(size==2)
		{
			LCD_DrawFRONT_COLOR(uRow,uCol,color);//���� 
			LCD_DrawFRONT_COLOR(uRow+1,uCol,color);//���� 
			LCD_DrawFRONT_COLOR(uRow,uCol+1,color);//���� 
			LCD_DrawFRONT_COLOR(uRow+1,uCol+1,color);//���� 
			LCD_DrawFRONT_COLOR(uRow-1,uCol+1,color);//���� 
			LCD_DrawFRONT_COLOR(uRow+1,uCol-1,color);//����
			LCD_DrawFRONT_COLOR(uRow-1,uCol-1,color);//����  
			LCD_DrawFRONT_COLOR(uRow-1,uCol,color);//���� 
			LCD_DrawFRONT_COLOR(uRow,uCol-1,color);//����  
		}
		xerr+=delta_x ; 
		yerr+=delta_y ; 
		if(xerr>distance) 
		{ 
			xerr-=distance; 
			uRow+=incx; 
		} 
		if(yerr>distance) 
		{ 
			yerr-=distance; 
			uCol+=incy; 
		} 
	} 				 
}
//����ֱ��
//x0,y0:����
//len:�߳���
//color:��ɫ
void gui_draw_vline(u16 x0,u16 y0,u16 len,u16 color)
{
	if((len==0)||(x0>tftlcd_data.width)||(y0>tftlcd_data.height))return;
	LCD_Fill(x0,y0,x0,y0+len-1,color);	
}
//��ˮƽ��
//x0,y0:����
//len:�߳���
//color:��ɫ
void gui_draw_hline(u16 x0,u16 y0,u16 len,u16 color)
{
	if((len==0)||(x0>tftlcd_data.width)||(y0>tftlcd_data.height))return;
	LCD_Fill(x0,y0,x0+len-1,y0,color);	
}
//���һ��ɫ��.
//x0,y0,width,height:���꼰���ߴ�
//ctbl:��ɫ��,�������ʱwidth,�������ʱ��СΪheight
//mode:���ģʽ(����:������,���ϵ������;����:���ϵ���,���������)
//[7:1]:����
//[bit0]:0,����;1,����
void gui_fill_colorblock(u16 x0,u16 y0,u16 width,u16 height,u16* ctbl,u8 mode)
{
	u16 i;
	if(height==0||width==0)return;
	if(mode&0x01)//����
	{
		for(i=0;i<width;i++)
		{
			gui_draw_vline(x0+i,y0,height-1,ctbl[i]);	
		}
	}else
	{
		for(i=0;i<height;i++)
		{
			gui_draw_hline(x0,y0+i,width-1,ctbl[i]);	
		}
	}
}   

//��һ����ɫƽ�����ɵ�����һ����ɫ
//srgb,ergb:��ʼ��ɫ����ֹ��ɫ.
//cbuf:��ɫ������(��len)
//len:���ɼ���(�����������ɫֵ����)
void gui_smooth_color(u32 srgb,u32 ergb,u16*cbuf,u16 len)
{
	u8 sr,sg,sb;
	short dr,dg,db;
	u16 r,g,b;	  
	u16 i=0;
 	sr=srgb>>16;
	sg=(srgb>>8)&0XFF;
	sb=srgb&0XFF;
	dr=(ergb>>16)-sr;
	dg=((ergb>>8)&0XFF)-sg;
	db=(ergb&0XFF)-sb;
 	for(i=0;i<len;i++)
	{
	 	r=sr+(dr*i)/len;
 	 	g=sg+(dg*i)/len;
	 	b=sb+(db*i)/len;
		r>>=3;
		g>>=2;
		b>>=3;
	    cbuf[i]=((r<<11)|(g<<5)|b);		   
	}
}

//��һ��ƽ�����ɵĲ�ɫ����(����)
//x,y,width,height:���ε�����ߴ�
//srgb,ergb:��ʼ����ֹ����ɫ
void gui_draw_smooth_rectangle(u16 x,u16 y,u16 width,u16 height,u32 srgb,u32 ergb)
{
	u16 i,j;
	u16 *colortbl;

	gui_smooth_color(srgb,ergb,colortbl,width);//�����ɫ��
 	for(i=0;i<width;i++)
	{	 
		for(j=0;j<height;j++)
		{
			LCD_DrawFRONT_COLOR(x+i,y+j,colortbl[i]);//����
		}
	}
}

//������
//x0,y0:���ε����Ͻ�����
//width,height:���εĳߴ�
//color:��ɫ
void gui_draw_rectangle(u16 x0,u16 y0,u16 width,u16 height,u16 color)
{
	gui_draw_hline(x0,y0,width,color);
	gui_draw_hline(x0,y0+height-1,width,color);
	gui_draw_vline(x0,y0,height,color);
	gui_draw_vline(x0+width-1,y0,height,color);
}
//��Բ�Ǿ���/���Բ�Ǿ���
//x,y,width,height:Բ�Ǿ��ε�λ�úͳߴ�
//r:Բ�ǵİ뾶.
//mode:0,�����ο�;1,������.
//upcolor:�ϰ벿����ɫ
//downcolor:�°벿����ɫ
void gui_draw_arcrectangle(u16 x,u16 y,u16 width,u16 height,u8 r,u8 mode,u16 upcolor,u16 downcolor)
{
	u16 btnxh=0;
	if(height%2)btnxh=height+1;//��ż������
	else btnxh=height;
	if(mode)//���
	{
 		gui_fill_rectangle(x+r,y,width-2*r,btnxh/2,upcolor);			//����
  		gui_fill_rectangle(x+r,y+btnxh/2,width-2*r,btnxh/2,downcolor);	//����
		gui_fill_rectangle(x,y+r,r,btnxh/2-r,upcolor);					//����
		gui_fill_rectangle(x,y+btnxh/2,r,btnxh/2-r,downcolor);			//����
		gui_fill_rectangle(x+width-r,y+r,r,btnxh/2-r,upcolor);			//����
		gui_fill_rectangle(x+width-r,y+btnxh/2,r,btnxh/2-r,downcolor);	//����
	}else
	{
		gui_draw_hline (x+r,y,width-2*r,upcolor);					//��		   
		gui_draw_hline (x+r,y+btnxh-1,width-2*r,downcolor);			//��		   
		gui_draw_vline (x,y+r,btnxh/2-r,upcolor);					//����		   
		gui_draw_vline (x,y+btnxh/2,btnxh/2-r,downcolor);			//����		   
		gui_draw_vline (x+width-1,y+r,btnxh/2-r,upcolor);			//����
		gui_draw_vline (x+width-1,y+btnxh/2,btnxh/2-r,downcolor);	//����				   
	}
	gui_draw_arc(x,y,x+r,y+r,x+r,y+r,r,upcolor,mode);//����	
	gui_draw_arc(x,y+btnxh-r,x+r,y+btnxh-1,x+r,y+btnxh-r-1,r,downcolor,mode);//����	
	gui_draw_arc(x+width-r,y,x+width,y+r,x+width-r-1,y+r,r,upcolor,mode);	 //����
	gui_draw_arc(x+width-r,y+btnxh-r,x+width,y+btnxh-1,x+width-r-1,y+btnxh-r-1,r,downcolor,mode);//����
}

//������
//x0,y0:���ε����Ͻ�����
//width,height:���εĳߴ�
//color:��ɫ
void gui_fill_rectangle(u16 x0,u16 y0,u16 width,u16 height,u16 color)
{	  							   
	if(width==0||height==0)return;//�Ƿ�.	 
	LCD_Fill(x0,y0,x0+width-1,y0+height-1,color);	   	   
}
//��ʵ��Բ
//x0,y0:����
//r�뾶
//color:��ɫ
void gui_fill_circle(u16 x0,u16 y0,u16 r,u16 color)
{											  
	u32 i;
	u32 imax = ((u32)r*707)/1000+1;
	u32 sqmax = (u32)r*(u32)r+(u32)r/2;
	u32 x=r;
	gui_draw_hline(x0-r,y0,2*r,color);
	for (i=1;i<=imax;i++) 
	{
		if ((i*i+x*x)>sqmax) 
		{
			// draw lines from outside  
			if (x>imax) 
			{
				gui_draw_hline (x0-i+1,y0+x,2*(i-1),color);
				gui_draw_hline (x0-i+1,y0-x,2*(i-1),color);
			}
			x--;
		}
		// draw lines from inside (center)  
		gui_draw_hline(x0-x,y0+i,2*x,color);
		gui_draw_hline(x0-x,y0-i,2*x,color);
	}
}
//�������ڻ���
//(sx,sy),(ex,ey):�趨����ʾ��Χ
//(x,y):������
//color:��ɫ
void gui_draw_expoint(u16 sx,u16 sy,u16 ex,u16 ey,u16 x,u16 y,u16 color)	    
{
	u16 tempcolor;
	if(x<=ex&&x>=sx&&y<=ey&&y>=sy)
	{
		tempcolor=FRONT_COLOR;
		FRONT_COLOR=color;
		LCD_DrawPoint(x,y);	    
		FRONT_COLOR=tempcolor;
	}
}
//��8��(Bresenham�㷨)		  
//(sx,sy),(ex,ey):�趨����ʾ��Χ
//(rx,ry,a,b):����
//color:��ɫ
void gui_draw_circle8(u16 sx,u16 sy,u16 ex,u16 ey,u16 rx,u16 ry,int a,int b,u16 color)
{
	gui_draw_expoint(sx,sy,ex,ey,rx+a,ry-b,color);              
	gui_draw_expoint(sx,sy,ex,ey,rx+b,ry-a,color);                       
	gui_draw_expoint(sx,sy,ex,ey,rx+b,ry+a,color);                           
	gui_draw_expoint(sx,sy,ex,ey,rx+a,ry+b,color);             
	gui_draw_expoint(sx,sy,ex,ey,rx-a,ry+b,color);                  
	gui_draw_expoint(sx,sy,ex,ey,rx-b,ry+a,color);               
	gui_draw_expoint(sx,sy,ex,ey,rx-b,ry-a,color);                      
	gui_draw_expoint(sx,sy,ex,ey,rx-a,ry-b,color);                  
}	    
//��ָ��λ�û�һ��ָ����С��Բ
//(rx,ry):Բ��
//(sx,sy),(ex,ey):�趨����ʾ��Χ
//r    :�뾶
//color:��ɫ
//mode :0,�����;1,���
void gui_draw_arc(u16 sx,u16 sy,u16 ex,u16 ey,u16 rx,u16 ry,u16 r,u16 color,u8 mode)
{
	int a,b,c;
	int di;	  
	a=0;b=r;	  
	di=3-(r<<1);	//�ж��¸���λ�õı�־
	while(a<=b)
	{
		if(mode)for(c=a;c<=b;c++)gui_draw_circle8(sx,sy,ex,ey,rx,ry,a,c,color);//��ʵ��Բ
 		else gui_draw_circle8(sx,sy,ex,ey,rx,ry,a,b,color);					   //������Բ
		a++;
		//ʹ��Bresenham�㷨��Բ     
		if(di<0)di +=4*a+6;	  
		else
		{
			di+=10+4*(a-b);   
			b--;
		} 							  
	}
}
//����Բ
//x0,y0:����
//rx:x����뾶
//ry:y����뾶
//color:��Բ����ɫ
void gui_draw_ellipse(u16 x0, u16 y0, u16 rx, u16 ry,u16 color) 
{
	u32 OutConst, Sum, SumY;
	u16 x,y;
	u16 xOld;
	u32 _rx = rx;
	u32 _ry = ry;
	if(rx>x0||ry>y0)return;//�Ƿ�.
	OutConst = _rx*_rx*_ry*_ry+(_rx*_rx*_ry>>1);  // Constant as explaint above 
	// To compensate for rounding  
	xOld = x = rx;
	for (y=0; y<=ry; y++) 
	{
		if (y==ry)x=0; 
		else 
		{
			SumY =((u32)(rx*rx))*((u32)(y*y)); // Does not change in loop  
			while(Sum = SumY + ((u32)(ry*ry))*((u32)(x*x)),(x>0) && (Sum>OutConst)) x--;
		}
		// Since we draw lines, we can not draw on the first iteration		    
		if (y) 
		{
			gui_draw_line(x0-xOld,y0-y+1,x0-x,y0-y,color);
			gui_draw_line(x0-xOld,y0+y-1,x0-x,y0+y,color);
			gui_draw_line(x0+xOld,y0-y+1,x0+x,y0-y,color);
			gui_draw_line(x0+xOld,y0+y-1,x0+x,y0+y,color);
		}
		xOld = x;
	}
}
//�����Բ
//x0,y0:����
//rx:x����뾶
//ry:y����뾶
//color:��Բ����ɫ
void gui_fill_ellipse(u16 x0,u16 y0,u16 rx,u16 ry,u16 color) 
{
	u32 OutConst, Sum, SumY;
	u16 x,y;
	u32 _rx = rx;
	u32 _ry = ry;
	OutConst = _rx*_rx*_ry*_ry+(_rx*_rx*_ry>>1);  // Constant as explaint above  
	// To compensate for rounding 
	x = rx;
	for (y=0; y<=ry; y++) 
	{
		SumY =((u32)(rx*rx))*((u32)(y*y)); // Does not change in loop  
		while (Sum = SumY + ((u32)(ry*ry))*((u32)(x*x)),(x>0) && (Sum>OutConst))x--;    
		gui_draw_hline(x0-x,y0+y,2*x,color);
		if(y)gui_draw_hline(x0-x,y0-y,2*x,color);    
	}
}
//����ALPHA BLENDING�㷨.
//src:Դ��ɫ
//dst:Ŀ����ɫ
//alpha:͸���̶�(0~32)
//����ֵ:��Ϻ����ɫ.
u16 gui_alpha_blend565(u16 src,u16 dst,u8 alpha)
{
	u32 src2;
	u32 dst2;	 
	//Convert to 32bit |-----GGGGGG-----RRRRR------BBBBB|
	src2=((src<<16)|src)&0x07E0F81F;
	dst2=((dst<<16)|dst)&0x07E0F81F;   
	//Perform blending R:G:B with alpha in range 0..32
	//Note that the reason that alpha may not exceed 32 is that there are only
	//5bits of space between each R:G:B value, any higher value will overflow
	//into the next component and deliver ugly result.
	dst2=((((dst2-src2)*alpha)>>5)+src2)&0x07E0F81F;
	return (dst2>>16)|dst2;  
}  

//���м�λ����ʾһ���ַ���
//x,y,width,height:��ʾ��������.
//color:������ɫ.
//size:���ִ�С
//str:�ַ���
void gui_show_strmid(u16 x,u16 y,u16 width,u16 height,u16 color,u8 size,u8 *str)
{
	u16 xoff=0,yoff=0;
	u16 strlenth;
	u16 strwidth;
	if(str=='\0')return;
   	strlenth=strlen((const char*)str);	//�õ��ַ�������
	strwidth=strlenth*size/2;		//�ַ�����ʾռ�ÿ���
	if(height>size)yoff=(height-size)/2;
	if(strwidth<=width)//�ַ���û��������
 	{
		xoff=(width-strwidth)/2;	  
	}
	gui_show_ptstr(x+xoff,y+yoff,x+width-1,y+height-1,0,color,size,str,1);  
}

//���м�λ����ʾһ���ַ���
//x,y,width,height:��ʾ��������.
//color:������ɫ.
//size:���ִ�С
//str:�ַ���
//mode:0,�ǵ�����ʾ;1,������ʾ,2,������(ֻ�����ڵ���ģʽ)
void gui_show_strmidex(u16 x,u16 y,u16 width,u16 height,u16 color,u8 size,u8 *str,u8 mode)
{
	u16 xoff=0,yoff=0;
	u16 strlenth;
	u16 strwidth;
	if(str=='\0')return;
   	strlenth=strlen((const char*)str);	//�õ��ַ�������
	strwidth=strlenth*size/2;		//�ַ�����ʾռ�ÿ���
	if(height>size)yoff=(height-size)/2;
	if(strwidth<=width)//�ַ���û��������
 	{
		xoff=(width-strwidth)/2;	  
	}
	gui_show_ptstr(x+xoff,y+yoff,x+width-1,y+height-1,0,color,size,str,mode);  
}

//��ָ����ַ��ʼ��ʾһ��ASCII�ַ�
//x,y:��ʾ��ʼ����.
//xend,yend:x,y ������յ�����
//offset:��ʼ��ʾ��ƫ��
//color:������ɫ.
//size:���ִ�С
//chr:�ַ�
//mode:0,�ǵ�����ʾ;1,������ʾ.2,������(ֻ�����ڵ���ģʽ)
void gui_show_ptchar(u16 x,u16 y,u16 xend,u16 yend,u16 offset,u16 color,u16 size,u8 chr,u8 mode)
{
    u8 temp;
    u8 t1,t;
	u16 tempoff;
	u16 y0=y;		
	u16 csize=(size/8+((size%8)?1:0))*(size/2);		//�õ�����һ���ַ���Ӧ������ռ���ֽ���				     
	if(chr>' ')chr=chr-' ';//�õ�ƫ�ƺ��ֵ
	else chr=0;//С�ڿո��һ���ÿո����,����TAB��(��ֵΪ9)
	for(t=0;t<csize;t++)
	{   
		switch(size)
		{
			case 12:
				temp=ascii_1206[chr][t]; 	//����1206����
				break;
			case 16:
				temp=ascii_1608[chr][t];		//����1608����
				break;
			case 24:
				temp=ascii_2412[chr][t];		//����2412����
				break;
			default://��֧�ֵ�����
				return;
		} 
		tempoff=offset;
		if(x>xend)return;	//�������� 	
		if(tempoff==0)	//ƫ�Ƶ�ַ���� 
		{			
			for(t1=0;t1<8;t1++)
			{		    
				if(y<=yend)
				{
					if(temp&0x80)
					{ 
						if(mode==0x02)gui_draw_bigpoint(x,y,color);	 
						else LCD_DrawFRONT_COLOR(x,y,color);
					}else if(mode==0)LCD_DrawFRONT_COLOR(x,y,BACK_COLOR); 
				}
				temp<<=1;
				y++;
				if((y-y0)==size)
				{
					y=y0;
					x++;
					break;
				}
			}
		}else
		{
				y+=8;
				if((y-y0)>=size)//����һ���ֵĸ߶���
				{
					y=y0;		//y�������
 					tempoff--;   
				}
		}	 
	}						     
}

//��ʾlen������
//x,y :�������	 
//len :���ֵ�λ��
//color:��ɫ
//size:�����С
//num:��ֵ(0~2^64);
//mode:ģʽ.
//[7]:0,�����;1,���0.
//[3:0]:0,�ǵ�����ʾ;1,������ʾ.2,������(ֻ�����ڵ���ģʽ)
void gui_show_num(u16 x,u16 y,u8 len,u16 color,u8 size,long num,u8 mode)
{         	
	u8 t,temp;
	u8 enshow=0;						   
	for(t=0;t<len;t++)
	{
		temp=(num/gui_pow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				if(mode&0X80)gui_show_ptchar(x+(size/2)*t,y,tftlcd_data.width,tftlcd_data.height,0,color,size,'0',mode&0xf);//���0
				else gui_show_ptchar(x+(size/2)*t,y,tftlcd_data.width,tftlcd_data.height,0,color,size,' ',mode&0xf);
 				continue;
			}else enshow=1; 
		 	 
		}
		gui_show_ptchar(x+(size/2)*t,y,tftlcd_data.width,tftlcd_data.height,0,color,size,temp+'0',mode&0xf);
	}
}

//������תΪ�ַ���
//str:�ַ�����ŵ�ַ.
//num:���� 
u8* gui_num2str(u8*str,u32 num)
{
	u8 t,temp;
	u8 enrec=0;						   
	for(t=0;t<10;t++)
	{
		temp=(num/gui_pow(10,10-t-1))%10;
		if(enrec==0&&t<9)
		{
			if(temp==0)continue;//������Ҫ��¼
			else enrec=1; 		//��Ҫ��¼��.
		}
		*str=temp+'0';
		str++;
	}
	*str='\0';//���������.
	return str;
}

//������תΪ�ַ���
//num:����
//str:�ַ�����ŵ�ַ
void gui_num2strex(int n,char *str)
{
	char i=0,j=0,k=0;
	char s[6];
	
	do
	{
       s[i++]=n%10+'0';//ȡ��һ������
	}
	while ((n/=10)>0);//ɾ��������
	for(j=i-1;j>=0;j--)//���ɵ�����������ģ�����Ҫ�������
		str[k++]=s[j];	
   	str[k]='\0'; 
}

//��ָ��λ�ÿ�ʼ,��ʾָ�����ȷ�Χ���ַ���.
//x,y:��ʾ��ʼ����.
//xend:x�������ֹ����
//offset:��ʼ��ʾ��ƫ��
//color:������ɫ.
//size:���ִ�С
//str:�ַ���
//mode:0,�ǵ�����ʾ;1,������ʾ,2,������(ֻ�����ڵ���ģʽ)
void gui_show_ptstr(u16 x,u16 y,u16 xend,u16 yend,u16 offset,u16 color,u8 size,u8 *str,u8 mode)
{
 	u8 bHz=0;     	//�ַ���������  
	u8 EnDisp=0;  	//ʹ����ʾ	    				    				  	  
    while(*str!=0)	//����δ����
    { 
        if(!bHz)
        {
	        if(*str>0x80)bHz=1;	//���� 
	        else              	//�ַ�
	        {      	   
				if(EnDisp==0)	//��δʹ����ʾ
				{
					if(offset>=size/2)	//������һ���ַ�
					{
						offset-=size/2;	//����һ���ַ���ƫ��
					}else				//δ����һ���ַ���ƫ��
					{
						offset=offset%(size/2);	//�õ��ַ�ƫ����
						EnDisp=1;				//���Կ�ʼ��ʾ��
					}
				}
				if(EnDisp==1)	//ʹ����ʾ
				{
	 				gui_show_ptchar(x,y,xend,yend,offset,color,size,*str,mode);//��ʾһ���ַ�	 
			        if((xend-x)>size/2)x+=size/2;	//�ַ�,Ϊȫ�ֵ�һ��
					else x+=xend-x;					//δ��ȫ��ʾ
					if(offset)
					{
						x-=offset;
						offset=0;//���ƫ�� 
			        } 
				}
				if(x>=xend)return;//������,�˳� 
				str++; 
	        }
        }else//���� 
        {     
            bHz=0;//�к��ֿ� 
			if(EnDisp==0)//��δʹ��
			{
				if(offset>=size)//������һ����
				{
					offset-=size;//����
				}else
				{
					offset=offset%(size);//�õ��ַ�ƫ��
					EnDisp=1;//���Կ�ʼ��ʾ��
				}
			}	 	   
			if(EnDisp)
			{
 				//gui_show_ptfont(x,y,xend,yend,offset,color,size,str,mode); //��ʾ�������,������ʾ 	 
				if((xend-x)>size)x+=size; //�ַ�,Ϊȫ�ֵ�һ��
				else x+=xend-x;//δ��ȫ��ʾ				
				if(offset)
				{
					x-=offset;
					offset=0;//���ƫ�� 
		        }   
			}  
			if(x>=xend)return;//������,�˳�  
	        str+=2;  
        }						 
    }    
}

//��ָ��λ�ÿ�ʼ,��ʾָ�����ȷ�Χ���ַ���.(������Ч��ʾ)
//x,y:��ʾ��ʼ����.
//width:�����ʾ����
//offset:��ʼ��ʾ��ƫ��
//color:������ɫ.
//rimcolor:���ֱߵ���ɫ
//size:���ִ�С
//str:�ַ���
void gui_show_ptstrwhiterim(u16 x,u16 y,u16 xend,u16 yend,u16 offset,u16 color,u16 rimcolor,u8 size,u8 *str)
{
	gui_show_ptstr(x,y,xend,yend,offset,rimcolor,size,str,2);	//�Ȼ���(�ô�ŵ㻭)
	gui_show_ptstr(x,y,xend,yend,offset,color,size,str,1);		//����(��С�㻭)
}

//�õ��ַ�����ռ������
//str:�ַ���ָ��;
//linelenth:ÿ�еĳ���
//font:�����С
//����ֵ:�ַ�����ռ������
u32 gui_get_stringline(u8*str,u16 linelenth,u8 font)
{
	u16 xpos=0;
	u32	lincnt=1;//���پ���1��.
	if(linelenth<font/2)return 0XFFFFFFFF;//�޷�ͳ�����
	while(*str!='\0'&&lincnt!=0xffffffff)
	{										   
		if((*str==0x0D&&(*(str+1)==0X0A))||(*str==0X0A))//�ǻس�/���з�
		{ 
			if(*str==0X0D)str+=2;
			else str+=1;
			lincnt++;//������1
			xpos=0;
		}else if(*str>=0X81&&(*(str+1)>=0X40))//��gbk����
		{
			xpos+=font;
			str+=2;
			if(xpos>linelenth)//�Ѿ����ڱ���֮��
			{
				xpos=font;
				lincnt++;//������1
			}
		}else//���ַ�
		{
			xpos+=font/2;
			str+=1;
			if(xpos>linelenth)//�Ѿ����ڱ���֮��
			{
				xpos=font/2;
				lincnt++;//������1
			}				
		}	
	}
	return lincnt;
}

//���趨��������ʾ�ַ���,�������������ʾ
//str:�ַ���ָ��;
//x,y,width,height:��ʾ����
//font:�����С
//fcolor:������ɫ,�Ե��ӷ�ʽд��.
void gui_show_string(u8*str,u16 x,u16 y,u16 width,u16 height,u8 font,u16 fcolor)
{
	u16 xpos=x;
	u16 ypos=y;
	u16 endx=x+width-1;
	u16 endy=y+height-1;
 	if(width<font/2)return ;//�޷���ʾ���
	while(*str!='\0')//δ����
	{		
		if((*str==0x0D&&(*(str+1)==0X0A))||(*str==0X0A))//�ǻس�/���з�
		{ 
			if(*str==0X0D)str+=2;
			else str+=1;
 			xpos=x;
			ypos+=font;//y����16
		}else if(*str>=0X81&&(*(str+1)>=0X40))//��gbk����
		{
			if((xpos+font)>(endx+1))//�Ѿ����ڱ���֮��
			{
				xpos=x;
				ypos+=font;
 			}
			//gui_show_ptfont(xpos,ypos,endx,endy,0,fcolor,font,str,1);
			xpos+=font;//ƫ��
			str+=2;

		}else//���ַ�
		{
			if((xpos+font/2)>(endx+1))
			{
				xpos=x;
				ypos+=font;
			}	
			gui_show_ptchar(xpos,ypos,endx,endy,0,fcolor,font,*str,1);		   
			xpos+=font/2;
			str+=1;	 			
		}
		if(ypos>endy)break;//��������ʾ������.	
	}	  
}

//���趨��������ʾ�ַ���,�������������ʾ
//x,y,width,height:��ʾ����
//fcolor:������ɫ
//font:�����С
//str:�ַ���ָ��
//mode:0,�ǵ�����ʾ;1,������ʾ,2,������(ֻ�����ڵ���ģʽ)
void gui_show_stringex(u16 x,u16 y,u16 width,u16 height,u16 fcolor,u8 font,u8*str,u8 mode)
{
	u16 xpos=x;
	u16 ypos=y;
	u16 endx=x+width-1;
	u16 endy=y+height-1;
 	if(width<font/2)return ;//�޷���ʾ���
	while(*str!='\0')//δ����
	{		
		if((*str==0x0D&&(*(str+1)==0X0A))||(*str==0X0A))//�ǻس�/���з�
		{ 
			if(*str==0X0D)str+=2;
			else str+=1;
 			xpos=x;
			ypos+=font;//y����16
		}else if(*str>=0X81&&(*(str+1)>=0X40))//��gbk����
		{
			if((xpos+font)>(endx+1))//�Ѿ����ڱ���֮��
			{
				xpos=x;
				ypos+=font;
 			}
			//gui_show_ptfont(xpos,ypos,endx,endy,0,fcolor,font,str,mode);
			xpos+=font;//ƫ��
			str+=2;

		}else//���ַ�
		{
			if((xpos+font/2)>(endx+1))
			{
				xpos=x;
				ypos+=font;
			}	
			gui_show_ptchar(xpos,ypos,endx,endy,0,fcolor,font,*str,mode);		   
			xpos+=font/2;
			str+=1;	 			
		}
		if(ypos>endy)break;//��������ʾ������.	
	}	  
}

#endif
