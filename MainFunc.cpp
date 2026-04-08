//---------------------------------------------------------------------------
#include <vcl.h>
#include <math.h>
#include <glut.h>
#include <gl.h>
#include <glu.h>
#include <process.h>
#include <Ph3DFunc.h>
#pragma hdrstop

#include "MainFunc.h"

#define PI 3.1415926535  

int leftbottoncdown;
int move=1;
int rquad1 =-20;   
int rquad3 = 0;
int angle1 = 0;
int trans = 130;
int flag1 = 0;
int flag2 = 0;
int flag3 = 0;
int flag4 = 0;
int flag5 = 0;
int flag6 = 0;
float t=0;
int cartoon=2;

float an,pp1,bb1,qq1,ww1,sum=0,ii=0,jj=0;
float pp2,bb2,qq2,ww2;
float R=17;
int de=27;

float I=250000;
float Uo=1.26e-6;
float xx1,yy1;
float A=10;

int Xx=0,Yy=0,Zz=-20;

float fz(float x,float y)
{
	float q1,w1,b1,f1;
	float sum1=0;
	int i,j;
    for(i=-45;i<=45;i+=10)
	{
		q1=(1-x)/(cos(i*PI/180)*cos(i*PI/180));
		w1=(x-1)*(x-1)+(y-tan(i*PI/180))*(y-tan(i*PI/180));
		b1=pow(w1,1.5);
		if(b1!=0)
		f1=q1/b1;
		if(i==-45||i==40)
		{
			sum1=sum1+f1/2;
			continue;
		}
		sum1=sum1+f1;
	}
	for(i=45;i<=135;i+=10)
	{
   		q1=(1+y)/(sin(i*PI/180)*sin(i*PI/180));
		w1=(y-1)*(y-1)+(x-1/(tan(i*PI/180)))*(x-1/(tan(i*PI/180)));
		b1=pow(w1,1.5);
		if(b1!=0)
		f1=q1/b1;
		if(i==45||i==135)

		{
			sum1=sum1+f1/2;
			continue;
		}
		sum1=sum1+f1;
	}
	for(i=135;i<=225;i+=10)
	{
		q1=(1+x)/(cos(i*PI/180)*cos(i*PI/180));
		w1=(x-1)*(x-1)+(y+tan(i*PI/180))*(y+tan(i*PI/180));
		b1=pow(w1,1.5);
		if(b1!=0)
		f1=q1/b1;
		if(i==135||i==225)
		{
			sum1=sum1+f1/2;
			continue;
		}
		sum1=sum1+f1;
	}
 	for(i=225;i<=315;i+=15)
	{
  		q1=(1-y)/(sin(i*PI/180)*sin(i*PI/180));
		w1=(y+1)*(y+1)+(x-1/(tan(i*PI/180)))*(x-1/(tan(i*PI/180)));
		b1=pow(w1,1.5);
		if(b1!=0)
		f1=q1/b1;
		if(i==225||i==315)
		{
			sum1=sum1+f1/2;
			continue;
		}
		sum1=sum1+f1;
	}
	sum1=(Uo*(10*I)/(40*PI))*sum1;
    return(sum1);
}

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "TOpenGLAPPanel"
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
//---------------------------------------------------------------------------
//示例所设置的变量，可以使用也可以注释掉
//若删除此若干行代码会导致示例无法运行，但可以将其注释掉
//---------------------------------------------------------------------------

 	rquad1 =-20;
	rquad4 = 40;
 	r=20;flag_auto=0;flag_deminish=0;

//---------------------------------------------------------------------------
//以上为示例变量
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//自定义变量初始化区
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//自定义变量初始化区结束
//---------------------------------------------------------------------------

}
//--------------------------------------------------------------------------- 

void __fastcall TForm1::OpenGLAPPanelInit(TObject *Sender)
{
	glShadeModel(GL_SMOOTH);	   // Enable Smooth Shading
 	glClearColor(0, 0, 0, 1.0f);   // Black Background----Change Background HERE
 	glClearDepth(1.0f);			   // Depth Buffer Setup
 	glEnable(GL_DEPTH_TEST);	   // Enables Depth Testing
 	glEnable(GL_BLEND);
 	glDepthFunc(GL_LEQUAL);		   // The Type Of Depth Testing To Do
 	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
}

//---------------------------------------------------------------------------

void __fastcall TForm1::OpenGLAPPanelResize(TObject *Sender)
{
	if(OpenGLAPPanel->Height==0)
 	{
    	OpenGLAPPanel->Height=1;
 	}

 	glViewport(0,0,OpenGLAPPanel->Width,OpenGLAPPanel->Height);

 	glMatrixMode(GL_PROJECTION);
 	glLoadIdentity();

 	gluPerspective(10,(GLfloat)OpenGLAPPanel->Width/(GLfloat)OpenGLAPPanel->Height,0.1,2000);

	glMatrixMode(GL_MODELVIEW);
 	glLoadIdentity();
}

//---------------------------------------------------------------------------

void __fastcall TForm1::OpenGLAPPanelPaint(TObject *Sender)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);   // Clear Screen And Depth Buffer
 	glLoadIdentity();
 	glMatrixMode(GL_MODELVIEW);
 	glLoadIdentity();

 	glTranslatef(0.0f,0.0f,-800.0f);                      // Move To -800

 	glRotatef(-90,1,0,0);                                 // Rotate -90 round X
 	glRotatef(-90,0,0,1);                                 // Rotate -90 round Z

 	glTranslatef(trans,0,0);                              // Controled Move

//---------------------------------------------------------------------------
//设置光源
//---------------------------------------------------------------------------

	POINT3F lightPos0(0,0,180);
 	phSetLight(0,lightPos0,1,1);

 	POINT3F lightPos1(140,100,160);
 	phSetLight(7,lightPos1,5,9);

//---------------------------------------------------------------------------
//设置结束
//---------------------------------------------------------------------------

 	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   // Enable Alpha Mixtrue
 	glEnable(GL_BLEND);

 	GLUquadricObj *obj;                                  // Inital to Draw 3D Object
 	obj = gluNewQuadric();                               // Set Quadric Object
 	gluQuadricDrawStyle(obj,GLU_FILL);                   // Set 3D Object Properties
 	gluQuadricNormals(obj,GLU_SMOOTH);                   // Set Normals
 	gluQuadricTexture(obj,GL_FALSE);                     // Disable Texture

 	glDisable(GL_CULL_FACE);                             // Close Cull Face

 	glPushMatrix();

	glRotatef(rquad1,0.0,1.0,0.0);
 //  	glRotatef(rquad2,0.0,1.0,0.0);
   	glRotatef(rquad3,0.0,0.0,1.0);
//   	glRotatef(rquad4,0.0,0.0,1.0);

//---------------------------------------------------------------------------
//代码起始点
//---------------------------------------------------------------------------

//NO.1
/*
   //初始化点坐标
   POINT3F O(0,0,0),X(1,0,0),Y(0,1,0);
   //设定颜色，RGB模式
   phSetColor(10,10,10);
   //绘制坐标系
   phCoordinate(O,X,Y,60);

   //初始化点坐标
   POINT3F v1(0,0,0);

   //初始化点坐标
   POINT3F v2;
   v2.setPoint(3,-1,5);

   //初始化点坐标
   POINT3F v3;
   v3.x = 3;
   v3.y = 8;
   v3.z = -4;

   //初始化点数组坐标
   POINT3F v[30];

   for(int i = 0;i < 30;i++)
      {
       v[i].x = -8;
       v[i].y = i;
       v[i].z = 10*sin(i*PI/18);
      }

   //设置颜色，画点
   phSetColor(255,255,0);
   phPoint(v1,3);

   phSetColor(255,0,0);
   phPoint(v2,5);

   phSetColor(255,0,155);
   phPoint(v3,2);

   phSetColor(0,0,255);
   phPoint(v,30,4);
*/

//NO.2
/*
   //设置颜色
   RGBcolor color(100,100,150);
   POINT3F o(0,0,0),x(1,0,0),y(0,1,0);
    phSetColor(10,10,10);
    phCoordinate(o,x,y,70);
   //面的控制点
   POINT3F p[101][101];
   //面型的数学关系
   for(int i = 0;i < 101;i++)
      for(int j = 0;j < 101;j++)
         {
          //i,j不可乘以任何系数；
          p[i][j].x = -50 + i;
          p[i][j].y = -50 + j;
          p[i][j].z = 5*sin(PI*sqrt(p[i][j].x*p[i][j].x + p[i][j].y*p[i][j].y)/6 + angle );
         }
   //以框架方式填充
   glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
   //绘制面
   phSurface(&p[0][0],101,101,color);
*/
	if(cartoon==1)
	{
//		trans=185;
		POINT3F S1(Xx,Yy,Zz);
  	 	phTranslatef(S1);

  	  	POINT3F o1(0,0,0),x1(1,0,0),y1(0,1,0);
  	  	phSetColor(0,0,225);

      	glPushMatrix();
      	if(move==0){
	  	glRotatef(8*t,0,0,1); }

		glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
		phCoordinate(o1,x1,y1,70);
    	POINT3F p1[69][69];

 	   	for(int i1=0;i1<69;i1++)
 	   	{
			for(int j1=0;j1<69;j1++)
  	       	{
				p1[i1][j1].x=-34+i1;
        	    p1[i1][j1].y=-34+j1;
				if(A!=0) {
                xx1=(p1[i1][j1].x)/A;
      	      	yy1=(p1[i1][j1].y)/A;    }
           		if(xx1<0){
           		xx1=-xx1;    }
           		if(yy1<0){
         	  	yy1=-yy1;    }

		   		if((xx1>=0&&xx1<0.85)&&(yy1>=0&&yy1<0.8))
				{
            		p1[i1][j1].z=fz(xx1,yy1) ;
				}
				else if(xx1>1.2||yy1>1.22)
				{
           	  		p1[i1][j1].z=fz(xx1,yy1) ;
				}
				else if(xx1>0.85&&xx1<1.2)
				{
					p1[i1][j1].z=fz(0.8,yy1) ;
				}
				else
				{
					p1[i1][j1].z=fz(xx1,0.8);
				}
	  			if(xx1>0.85&&xx1<1.2&&yy1>0.85&&yy1<1.22)
				{
	  				p1[i1][j1].z=fz(0.8,0.8) ;
				}  
        	}
    	}
    	RGBcolor  color(12,170,12);
    	glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
    	phSurface(&p1[0][0],69,69,color);
		glPopMatrix();
	}
	if(cartoon==0)
	{
//		trans=-185;
 		POINT3F S2(Xx,Yy,Zz);
  	 	phTranslatef(S2);

		POINT3F o2(0,0,0),x2(1,0,0),y2(0,1,0);
  	  	phSetColor(0,0,225);

		glPushMatrix();
      	if(move==0){
	  	glRotatef(4*t,0,0,1); }

		glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
        phCoordinate(o2,x2,y2,80);
    	POINT3F p2[43][43];

		for(int i=0;i<43;i++)
 	   	{
			for(int j=0;j<43;j++)
  	       	{
                an=0;pp1=0;bb1=0;qq1=0;ww1=0;sum=0;
        		pp2=0;bb2=0;qq2=0;ww2=0;

        	  	p2[i][j].x=2.6*(-15+j)*cos((2*PI*(-15+i)/de));
        	  	p2[i][j].y=2.6*(-15+j)*sin((2*PI*(-15+i)/de));
			   //	p2[i][j].x=-34+i;
        	   //	p2[i][j].y=-34+j;

        		if(((p2[i][j].x)*(p2[i][j].x)+(p2[i][j].y)*(p2[i][j].y))<(R)*(R))
				{
        			for(jj=0;jj<30;jj++)
        		    {
        		    	qq1=-(p2[i][j].y)*R*sin(an*PI/180)-(p2[i][j].x)*R*cos(an*PI/180)+R*R;
        		        ww1=(((p2[i][j].x)-R*cos(an*PI/180))*((p2[i][j].x)-R*cos(an*PI/180))+((p2[i][j].y)-R*sin(an*PI/180))*((p2[i][j].y)-R*sin(an*PI/180)));
                        pp1=pow( ww1 , 1.5);
                        if(pp1!=0){
          		   	    bb1=qq1/pp1; }

                		qq2=-(p2[i][j].y)*R*sin((an+12)*PI/180)-(p2[i][j].x)*R*cos((an+12)*PI/180)+R*R;
                		ww2=(((p2[i][j].x)-R*cos((an+12)*PI/180))*((p2[i][j].x)-R*cos((an+12)*PI/180))+((p2[i][j].y)-R*sin((an+12)*PI/180))*((p2[i][j].y)-R*sin((an+12)*PI/180)));
                		pp2=pow( ww2 , 1.5);
                		if(pp2!=0){
                		bb2=qq2/pp2; }

                		sum=(sum+(bb1+bb2)*6);
                		if(sum>=65)sum=65;

                		an=an+12;
                	}
				}
            	else if(((p2[i][j].x)*(p2[i][j].x)+(p2[i][j].y)*(p2[i][j].y))>(R)*(R))
            	{
            		for(jj=0;jj<30;jj++)
                	{
                		qq1=-(p2[i][j].y)*R*sin(an*PI/180)-(p2[i][j].x)*R*cos(an*PI/180)+R*R;
                    	ww1=(((p2[i][j].x)-R*cos(an*PI/180))*((p2[i][j].x)-R*cos(an*PI/180))+((p2[i][j].y)-R*sin(an*PI/180))*((p2[i][j].y)-R*sin(an*PI/180)));
                    	pp1=pow( ww1 , 1.5);
                    	if(pp1!=0){
                    	bb1=qq1/pp1; }

                    	qq2=-(p2[i][j].y)*R*sin((an+12)*PI/180)-(p2[i][j].x)*R*cos((an+12)*PI/180)+R*R;
                    	ww2=(((p2[i][j].x)-R*cos((an+12)*PI/180))*((p2[i][j].x)-R*cos((an+12)*PI/180))+((p2[i][j].y)-R*sin((an+12)*PI/180))*((p2[i][j].y)-R*sin((an+12)*PI/180)));
                    	pp2=pow( ww2 , 1.5);
                    	if(p2!=0){
                    	bb2=qq2/pp2; }

                    	sum=sum+(bb1+bb2)*6;
                    	if(sum<=-35)sum=-55;

                    	an=an+12;
                	}
            	}
            	p2[i][j].z=((Uo*(10*I))/(4*PI))*sum;
			}
		}
		RGBcolor  color(12,170,12);
    	glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
		phSurface(&p2[0][0],43,43,color);
		glPopMatrix();
	}
//NO.3
/*
   //初始化点
   POINT3F v1(2,5,5);
   POINT3F v2(10,10,10);
   POINT3F v3(-20,-8,8);
   RGBcolor dif(100,0,0);
   RGBcolor amb(100,100,100);
   RGBcolor color(30,100,30);

   //绘制导弹
   phMissile(v3,v1);

   //绘制圆锥
   phSetMaterial(amb,dif);
   phCone(v1,v2,6);

   POINT3F v[11];

   v[0].x = 0;
   v[0].y = 0;
   v[0].z = 0;

   //绘制空间多边形
   for(int i = 1;i < 11;i++)
      {
       v[i].x = -50;
       v[i].y = -20*cos(PI*i/10);
       v[i].z = -30*sin(PI*i/10);
      }

   phSetColor(50,100,200);
   phPolygon(v,10);

*/
//NO.4
/*
   POINT3F Vertex[40];

   phSetColor(100,200,0);

   //画运动轨迹线
   //不要使用i设置坐标量，整型会出现尖锐转折
   float d = 0;
   for(int i = 0;i < 40;i++)
      {
       Vertex[i].setPoint(0,-100 + d,(-100 + d)
                         *(-100 + d)/75 - 50);
       d += 5;
      }
   //绘制多点控制的曲线
   phLine(Vertex,40,1);

   //三角形三顶点
   POINT3F v[3];
   v[0].setPoint(0,-10/2,-5.77/2);
   v[1].setPoint(0,0,11.55/2);
   v[2].setPoint(0,10/2,-5.77/2);

   //设置颜色
   phSetColor(200,100,200);

   //缩放时间，控制三角形运动速度
   int timespeed;
   timespeed = 3;

   //注意PUSHMATRIX和POPMATRIX的使用
   glPushMatrix();
    //平移三角形
    glTranslatef(0,-100 + t/timespeed
                 ,(-100 + t/timespeed)*(-100 + t/timespeed)/75
                  - 50);
    glPushMatrix();
     //绕垂直于三角形质心的轴旋转
     glRotatef(8*t,-1,0,0);
     //绘制三角形
     phTriangle(v);
    glPopMatrix();
   glPopMatrix();

   //定时重绘三角形
   if(t > 600) t = 0;
*/

//NO.5
/*
   //整体下移空间
   POINT3F S(0,0,-20);
   phTranslatef(S);

   //画坐标系
   POINT3F O(0,0,0),X(1,0,0),Y(0,1,0);
   phSetColor(50,50,50);
   phCoordinate(O,X,Y,50);

   //绘制旋转锥体
   POINT3F O1(0,0,0),O2(0,20,20),O3(0,0,-1),O4(0,0,-5);

   //旋转中心轴作正弦摆动
   O2.y = 20 * sqrt(2) * sin( ( 45 + 5 * sin(t/6) ) * PI / 180 );
   O2.z = 20 * sqrt(2) * cos( ( 45 + 5 * sin(t/6) ) * PI / 180 );

   //注意格式
   glPushMatrix();
     //绕Z轴旋转，先设置公转轴
     glRotatef(3*t,0,0,1);
     glPushMatrix();
       //用线条框架显示模型
       glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
       //设置自转轴旋转
       phRotate(O1,O2,-5*t);
       //设置圆锥颜色
       phSetColor(150,150,150);
       //画圆锥
       phCone(O2,O1,15);
     glPopMatrix();
   glPopMatrix();

   //画底面圆盘
   glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
   phCylinder(O3,O4,30);
*/

//NO.6
/*
   //初始化点坐标
   POINT3F K(0,0,0),X(1,0,0),Y(0,1,0);
   //设定颜色，RGB模式
   phSetColor(10,10,10);
   //绘制坐标系
   phCoordinate(K,X,Y,60);

   //设置中心球颜色
   phSetColor(50,50,50);
   //以框架方式填充
   glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);

   //设置球心坐标
   POINT3F S(0,0,0);
   POINT3F O(0,50,50);
   POINT3F P(0,40,50);
   POINT3F Q(0,-30,10);

   //画中心球体
   glPushMatrix();
     glRotatef(2*t,0,0,1);
     phSphere(S,20);
   glPopMatrix();

   //设置为面填充
   glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);

   //画蓝球和红球
   glPushMatrix();
     //控制蓝球旋转轴
     glRotatef(2*t,0,-1,1);
     //设置为蓝色
     phSetColor(150,150,250);
     //画蓝球
     phSphere(O,5);
     //状态矩阵压入堆栈
     glPushMatrix();
       //转移坐标中心到O点
       phTranslatef(O);
       //控制绿球在新坐标系中的旋转轴
       glRotatef(5*t,0,0,1);
       //设置为绿色
       phSetColor(50,200,50);
       //画绿球，phPosition函数将原球心坐标P转
       //换到已平移至O点的坐标系中的相应坐标值
       phSphere(phPosition(O,P),2);
     //弹出状态矩阵
     glPopMatrix();
   glPopMatrix();

   //设置颜色为红色
   phSetColor(255,50,50);

   //绕一任意轴旋转
   glPushMatrix();
     POINT3F BEN(0,1,10),END(0,-2,10);
     phRotate(BEN,END,5*t);
     phSphere(Q,2);
   glPopMatrix();
*/

//---------------------------------------------------------------------------
//代码终止点
//---------------------------------------------------------------------------

	glPopMatrix();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
	OpenGLAPPanel -> Refresh();
 	if(flag1 == 1)Zz += 1;
    if(flag2 == 1)Zz -= 1;
	if(flag3 == 1){Xx -= 1;Yy -= 1;}
    if(flag4 == 1){Xx += 1;Yy += 1;}
 	if(flag5 == 1)trans -= 15;
 	if(flag6 == 1)trans += 15;

 	t += 0.5;

 	angle1 -= 0.5;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::upMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
 	up->Picture->LoadFromFile("upb.bmp");
 	flag1 = 1;
	Edit_Z_is -> Text = Zz + 20;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::upMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
  	up->Picture->LoadFromFile("upa.bmp");
	flag1 = 0;
	Edit_Z_is -> Text = Zz + 20;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::downMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	down->Picture->LoadFromFile("downb.bmp");
	flag2 = 1;
	Edit_Z_is -> Text = Zz + 20;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::downMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
	down->Picture->LoadFromFile("downa.bmp");
	flag2 = 0;
	Edit_Z_is -> Text = Zz + 20;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::leftMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	left->Picture->LoadFromFile("leftb.bmp");
 	flag3 = 1;
	Edit_X_is -> Text = Xx;
	Edit_Y_is -> Text = Yy;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::leftMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
	left->Picture->LoadFromFile("lefta.bmp");
	flag3 = 0;
	Edit_X_is -> Text = Xx;
	Edit_Y_is -> Text = Yy;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::rightMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
 	right->Picture->LoadFromFile("rightb.bmp");
 	flag4 = 1;
	Edit_X_is -> Text = Xx;
	Edit_Y_is -> Text = Yy;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::rightMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
	right->Picture->LoadFromFile("righta.bmp");
	flag4 = 0;
	Edit_X_is -> Text = Xx;
	Edit_Y_is -> Text = Yy;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::turnMAXMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	turnMAX -> Picture -> LoadFromFile("centerb.bmp");
    flag6 = 1;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::turnMAXMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	turnMAX -> Picture -> LoadFromFile("centera.bmp");
	flag6 = 0;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::turnMINMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	turnMIN -> Picture -> LoadFromFile("centerbb.bmp");
    flag5 = 1;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::turnMINMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	turnMIN -> Picture -> LoadFromFile("centeraa.bmp");
    flag5 = 0;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button4Click(TObject *Sender)
{
	A=A+1;
	R=R+1;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button5Click(TObject *Sender)
{
	A=A-1;
	R=R-1;
}
//---------------------------------------------------------------------------

int StartX=0, StartY=0;

void __fastcall TForm1::OpenGLAPPanelMouseMove(TObject *Sender,
      TShiftState Shift, int X, int Y)
{
	if(leftbottoncdown==1)
	{
		rquad1-=0.25*(Y-StartY);
		rquad3-=0.25*(X-StartX);
		StartX=X;
		StartY=Y;
	}
	else
	{
    	flag1=0;
		flag2=0;
		flag3=0;
		flag4=0;
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::OpenGLAPPanelMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	leftbottoncdown=1;
	StartX = X;
  	StartY = Y;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::OpenGLAPPanelMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	leftbottoncdown=0;
}
//---------------------------------------------------------------------------
 
void __fastcall TForm1::ComboBox_ChoiseCartoonChange(TObject *Sender)
{
	move = ComboBox_ChoiseCartoon -> ItemIndex;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::EXITClick(TObject *Sender)
{
	exit(0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton1Click(TObject *Sender)
{
	cartoon=0;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::RadioButton2Click(TObject *Sender)
{
	cartoon=1;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ScrollBar_RChange(TObject *Sender)
{
    R = ScrollBar_R -> Position;
	Edit_R -> Text = (int)R;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ScrollBar_AChange(TObject *Sender)
{
	A = ScrollBar_A -> Position;
	Edit_A -> Text = (int)A;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ScrollBar_IChange(TObject *Sender)
{
	I = (ScrollBar_I -> Position);
	Edit_I -> Text = (int)(10*I)*0.0000012;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::RePositionMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	Zz = -20;
	Xx = 0;
	Yy = 0;
	Edit_X_is -> Text = 0.0;
	Edit_Y_is -> Text = 0.0;
	Edit_Z_is -> Text = 0.0;
    rquad1=-20;
	rquad3=0;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ABOUTClick(TObject *Sender)
{
	Application->MessageBox("本软件属于李元杰教授课题组\n\n制作人：测控技术与仪器0202班\n\t刘泽西\n\t吴磊\n联系电话：02787184334", "关于 三维演示", MB_OK);

}
//--------------------------------------------------------------------------- 
void __fastcall TForm1::USEClick(TObject *Sender)
{
	Application->MessageBox("1.软件运行后先从“选择演示种类”框中任选其一（方线圈或圆线圈）\n2.图像出来后可直接使用鼠标拖拽以改变视角进行观察，\n  也可以从“选择动画种类”下拉框中选择图像自动旋转。\n3.面板下方有按钮可以对图像进行放大或者缩小。\n4.左边面板上有三个参数可以改变用于观察变化。\n5.左下方一组按钮可以改变坐标原点的位置，即改变图形位置。\n  复位键使其恢复初始值。", "操作说明", MB_OK);
}
//---------------------------------------------------------------------------

