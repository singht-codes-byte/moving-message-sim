#include<graphics.h>
#include<stdlib.h>
#include<stdio.h>
#include<conio.h>
#include<dos.h>
#include <hfont.h>

#define DP 0x378
#define CP 0X37A
#define CLKH 0x09
#define CLKL 0x0B
#define RESET 0x03
#define DD 500

union REGS in,out;
unsigned char msg[500];
unsigned char current_data[30];
int m=0;
char option[8][20]={
"General Char",
"Half Char",
"Matra",
"Special Char",
"Space",
"Del",
"Done"
};


void init_disp()
{
	outportb(DP,0x00);
//	outportb(CP,0x0B);
	outportb(CP,RESET);
	delay(1000);
	outportb(CP,0x0B);
}

void show_mouse()
{
	in.x.ax=1;
	int86(51,&in,&out);
}
void get_mouse(int *x,int *y,int *click)
{
	in.x.ax=3;
	int86(51,&in,&out);
	*x=out.x.cx;
	*y=out.x.dx;
	*click=out.x.bx;
}
void hide_mouse()
{
	in.x.ax=2;
	int86(51,&in,&out);
}
void set_limits(int x,int y)
{
	in.x.ax=7;
	in.x.cx=0;
	in.x.dx=x;
	int86(51,&in,&out);
	in.x.ax=8;
	in.x.cx=0;
	in.x.dx=y;
	int86(51,&in,&out);
}
void make_grid(int x,int y,int col,int row)
{
	int i,j,t=x;
	setcolor(1);
	for(i=0;i<row;i++,y+=55)
	{
		x=t;
		for(j=0;j<col;j++,x+=55)
		{
			rectangle(x,y,x+50,y+50);
//			rectangle(x+5+j*50+j*5, y, x+5+j*50+j*5 + 50,y+50);
		}
	}
}

int trace_grid(int x,int y,int col,int row)
{
	int mx,my,click,i,j,t=x;
	get_mouse(&mx,&my,&click);
	for(i=0;i<row;i++,y+=55)
	{
		x=t;
		for(j=0;j<col;j++,x+=55)
		{
			if((mx>x)&&(mx<x+50)&&(my>y)&&(my<y+50))
			{
				setcolor(15);
				rectangle(x,y,x+50,y+50);
				return((i*10)+(j+1));
			}
		}
	}
	return 0;
}
void fill_grid(int type,int x,int y)
{
	int i,j,row,col,h,t,l,t1;
	unsigned char ch,mask;
	setcolor(11);
	if(type==1)
	{
		row=5;
		col=10;
		for(i=0;i<row;i++,y+=55)
		{
			t1=x;
			for(j=0;j<col;j++,x+=55)
			{
				t=x;
				if(full_char[i*10+j][0] == '\0')
					return;
				for(l=0;l<9;l++)
				{
					if(full_char[i*10+j][l] != '\0')
					{
						ch=full_char[i*10+j][l];
						mask=0x01;
						for(h=0;h<8;h++)
						{
							if(ch&mask)
								circle(x+10,y+10+h*4,1);
							mask=mask<<1;
						}
						x+=4;
					}
				}
				x=t;
			}
			x=t1;
		}
	}
	if(type==2)
	{
		row=3;
		col=10;
		for(i=0;i<row;i++,y+=55)
		{
			t1=x;
			for(j=0;j<col;j++,x+=55)
			{
				t=x;
				if(half_char[i*10+j][0] == '\0')
					return;
				for(l=0;l<7;l++)
				{
					if(half_char[i*10+j][l] != '\0')
					{
						ch=half_char[i*10+j][l];
						mask=0x01;
						for(h=0;h<8;h++)
						{
							if(ch&mask)
								circle(x+10,y+10+h*4,1);
							mask=mask<<1;
						}
						x+=4;
					}
				}
				x=t;
			}
			x=t1;
		}

	}
	if(type==3)
	{
		row=2;
		col=10;
		for(i=0;i<row;i++,y+=55)
		{
			t1=x;
			for(j=0;j<col;j++,x+=55)
			{
				t=x;
				if((i*10+j)==11)
					return;
				for(l=0;l<7;l++)
				{
					ch=matra[i*10+j][l];
					mask=0x01;
					for(h=0;h<8;h++)
					{
						if(ch&mask)
							circle(x+10,y+10+h*4,1);
						mask=mask<<1;
					}
					x+=4;
				}
				x=t;
			}
			x=t1;
		}

	}
	if(type==4)
	{
		row=1;
		col=10;
		for(i=0;i<row;i++,y+=55)
		{
			t1=x;
			for(j=0;j<col;j++,x+=55)
			{
				t=x;
				if(special_char[i*10+j][0] == '\0')
					return;
				for(l=0;l<8;l++)
				{
					if(special_char[i*10+j][l] != '\0')
					{
						ch=special_char[i*10+j][l];
						mask=0x01;
						for(h=0;h<8;h++)
						{
							if(ch&mask)
								circle(x+10,y+10+h*4,1);
							mask=mask<<1;
						}
						x+=4;
					}
				}
				x=t;
			}
			x=t1;
		}

	}
}
void show_options()
{
	int i,x,y;
	x=530;
	y=3;
	for(i=0;i<7;i++,y+=20)
	{
		setcolor(1);
		rectangle(x,y,x+100,y+15);
		setcolor(15);
		outtextxy(x+3,y+5,option[i]);
	}

}

int trace_options()
{

	int i,x,y,mx,my,click;
	get_mouse(&mx,&my,&click);
	x=530;
	y=3;
	setcolor(10);
	for(i=0;i<7;i++,y+=20)
	{
		if((mx<x+100)&&(mx>x)&&(my>y)&&(my<y+15))
		{
			rectangle(x,y,x+100,y+15);
			return(i+1);
		}
	}
	return 0;
}

void clearall()
{
	cleardevice();
	make_grid(0,200,10,5);
	setcolor(15);
	outtextxy(1,1,"Select the type of characters and then the character itself.");
	show_options();
}
void clearmsg()
{
	int i;
	m=0;
	for(i=0;i<30;i++)
	{
		current_data[i]=0x00;
	}
	for(i=0;i<200;i++)
	{
		msg[i]=0x00;
	}
}
void show_count()
{
	char temp[5];
	itoa(m,temp,10);
	setcolor(0);
	outtextxy(600,400,"ллллл");
	setcolor(15);
	outtextxy(600,400,temp);
}

void disp_msg(int i,int show)
{
	unsigned char ch,mask;
	int x=310,y=80,l,h,z,k=5;
	show_count();
	if(m!=0)
	{
		for(l=0;l<30;l++)
		{
			if((i+l)>=0)
				current_data[l]=msg[i+l];
			else
				current_data[l]=0x00;
		}
		while(--k!=0)
		{
		x=310;
		for(l=29;l>=0;l--)
		{
			if(show)
			{
				outportb(CP,CLKL);
//				for(z=0;z<DD;z++);
//				for(z=0;z<DD;z++);
			}
			ch=current_data[l];
			mask=0x01;
			for(h=0;h<8;h++)
			{
				if(ch&mask)
				{
					setcolor(15);
					circle(x+10,y+10+h*10,3);
					circle(x+10,y+10+h*10,2);
					circle(x+10,y+10+h*10,1);
				}
				else
				{
					setcolor(0);
					circle(x+10,y+10+h*10,3);
					circle(x+10,y+10+h*10,2);
					circle(x+10,y+10+h*10,1);
				}
				mask=mask<<1;
			}
			x-=10;
			if(show)
			{
				outportb(DP,0x00);
				outportb(DP,ch);
				if(l==0)
					outportb(DP,0x00);
				outportb(CP,CLKH);
				for(z=0;z<DD;z++);
//				for(z=0;z<DD;z++);

			}


		}
		}
	}
}
/*void cleardisp()
{
	int x=20,y=80,l,h;
	setcolor(0);
	for(l=0;l<30;l++)
	{
		for(h=0;h<8;h++)
		{
			circle(x+10,y+10+h*10,3);
			circle(x+10,y+10+h*10,2);
			circle(x+10,y+10+h*10,1);
		}
		x+=10;
	}
} */
void run()
{
	int i=-30;
	while(!kbhit())
	{
		if(i++==m)
			i=-30;
		disp_msg(i,1);
//		delay(200);
//		cleardisp();
	}
	init_disp();
}
void graph_mode()
{
	int gd,gm;
	gd=DETECT;
	initgraph(&gd,&gm,"c:\\tc\\bgi");
}
void main()
{
	int x,y,click,type=0,k=0,i=0,h=0,done=0;
	char fname[100],ch;
	unsigned char cc;
	FILE *fp;

	init_disp();
	while(1)
	{
		clrscr();
		printf("\nWELCOME TO MOVING MESSAGE DISPLAY PROGRAM\n\n");
		printf("\n1. Open saved Message\n\n");
		printf("2. Save Message\n\n");
		printf("3. Create Message\n\n");
		printf("4. RUN Message\n\n");
		printf("5. EXIT\n\n\n");

		printf("Enter your choice:");
		ch=getche();
		delay(500);
		if(ch=='1')
		{
			clrscr();
			printf("\nMOVING MESSAGE DISPLAY - OPEN FILE\n\n");
			printf("Enter the file name to open:");
			gets(fname);
			fp=fopen(fname,"rb");
			if(fp==NULL)
			{
				printf("\n\nNo such file exist");
				getch();
			}
			else
			{
				clearmsg();
				i=0;
				m=0;
				do
				{
					ch=fgetc(fp);
					msg[i++]=ch;
					m++;
				}while(ch!=EOF);
				msg[i-1]=0x00;
				printf("\n\nFile Successfully Loaded.");
				fclose(fp);
			}
			getch();
		}
		if(ch=='2')
		{
			clrscr();
			printf("MOVING MESSAGE DISPLAY-SAVE FILE");
			if(m>0)
			{
				printf("\n\nEnter the file name to save:");
				gets(fname);
				fp=fopen(fname,"wb");
				if(fp==NULL)
				{
					printf("\n\nCannot create file");
					getch();
				}
				else
				{
					i=0;
					while(i<=m)
						fputc(msg[i++],fp);
					printf("\n\nFile SAVED successfully");
					fclose(fp);
				}
			}
			else
				printf("\n\nFirst create message or open file");
			getch();
		}
		if(ch=='3')
		{
			done=0;
			graph_mode();
			clearall();
			clearmsg();
			show_mouse();
			set_limits(getmaxx(),getmaxy());
//			make_grid(0,200,10,5);
//			setcolor(15);
//			outtextxy(1,1,"Select the type of characters and then the character itself.");
//			show_options();
			while(!done)
			{
				get_mouse(&x,&y,&click);
//				gotoxy(20,1);
//				printf("Current position of mouse: x=%4d y=%4d\n",x,y);
/*				gotoxy(20,2);
				if(!(click&0x000f))
				{
					printf("No    button pressed");
				}*/
				if(click&0x0001)
				{
					k=0;
					make_grid(0,200,10,5);
		//			printf("Left  button pressed");
		//			gotoxy(30,4);
					k=trace_grid(0,200,10,5);
					if(k)
					{
						if((type==1)&&(k<=47))
						{
							for(i=0;i<9;i++,m++)
							{
								if(full_char[k-1][i]=='\0')
									break;
								msg[m]=full_char[k-1][i];
							}
							if(m>30)
							{
//								cleardisp();
								disp_msg(m-30,0);
							}
							else
								disp_msg(0,0);
							delay(500);
						}
						if((type==2)&&(k<=20))
						{

							for(i=0;i<9;i++,m++)
							{
								if(half_char[k-1][i]=='\0')
									break;
								msg[m]=half_char[k-1][i];
							}
							if(m>30)
							{
//								cleardisp();
								disp_msg(m-30,0);
							}
							else
								disp_msg(0,0);
							delay(500);
						}
						if((type==3)&&(k<=10))
						{
							//special condition for ae,aae,u,uu
							if((k>=4)&&(k<=7))
							{
								if(k<=5)
								{
									m-=6;
									for(i=0;i<6;i++,m++)
										msg[m]=matra[k-1][i] | msg[m];
								}
								if(k>=6)
								{
									m-=3;
									for(i=0;i<4;i++,m++)
										msg[m]=matra[k-1][i] | msg[m];
								}
							}
							else
							{
								for(i=0;i<9;i++,m++)
								{
									if(matra[k-1][i]=='\0')
										break;
									msg[m]=matra[k-1][i];
								}
							}
							if(m>30)
							{
//								cleardisp();
								disp_msg(m-30,0);
							}
							else
								disp_msg(0,0);
							delay(500);
						}
						if((type==4)&&(k<=8))
						{
							msg[++m]=0x00;
							msg[++m]=0x00;
							for(i=0;i<9;i++,m++)
							{
								if(special_char[k-1][i]=='\0')
									break;
								msg[m]=special_char[k-1][i];
							}
							if(m>30)
							{
//								cleardisp();
								disp_msg(m-30,0);
							}
							else
								disp_msg(0,0);
							delay(500);
						}
		//				gotoxy(30,4);
		//				printf("You clicked %4d th box",h);
					}
					else
					{
						clearall();
						fill_grid(type,0,200);
						show_options();
						h=trace_options();
						if(h<=4)
						{
							clearall();
							type=h;
							fill_grid(type,0,200);
						}
						if(h==5)
						{
							if(m>0)
								m+=5;
							delay(300);
						}
						if(h==6)
						{
							if(m>0)
								msg[--m]=0x00;
							delay(100);
						}
						if(h==7)
						{
							hide_mouse();
							done=1;
						}
						if(m>30)
							disp_msg(m-30,0);
						else
							disp_msg(0,0);
					}
				}
			}
			closegraph();
		}
		if(ch=='4')
		{
			graph_mode();
			outtextxy(4,4,"MOVING MESSAGE DISPLAY");
			if(m==0)
			{
				outtextxy(10,20,"SORRY! No message to run");
				getch();
			}
			else
				run();
			closegraph();
		}
		if(ch=='5')
			break;
	}
	init_disp();
}