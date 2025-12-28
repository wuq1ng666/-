#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdbool.h>
#include <graphics.h>//图形库,帮助新手快速入门图形编程 easyx
#include <mmsystem.h>//包含多媒体设备接口头文件,一定放在graphics.h下面
#pragma comment(lib,"Winmm.lib")//加载静态库
#include <conio.h>//_getch()的头文件，不是C语言的标准函数
#include <time.h>
#include <windows.h>
enum Size//窗口的高度和宽
{
	//窗口尺寸
	WIDTH = 591,
	HEIGHT = 864,
	//玩家飞机尺寸
	PLAN_WIDTH = 76,
	PLAN_HEIGHT = 86,
	//子弹尺寸
	BULLET_WIDTH = 19,
	BULLET_HEIGHT = 24,
	//子弹数目
	BULLET_NUM = 30,
	//敌机数目
	ENEMY_NUM = 10,
	//敌机尺寸
	BIG,
	SMALL,
	BIG_WIDTH = 104,
	BIG_HEIGHT = 148,
	SMALL_WIDTH = 52,
	SMALL_HEIGHT = 39,
	//敌机血量
	BIG_PH = 3,
	SMALL_PH = 1
};

#define PLAYER_SPEED 10 //玩家移动速度
#define ENEMY_SPEED 5//敌机移动速度
#define BULLET_SPEED 10//子弹移动速度
//加载游戏主界面
void ShowStartScreen();
//加载图片函数
void loadImg();
//游戏图片的绘制函数
void gameDraw();
//玩家飞机初始化  子弹初始化
void gameInit();
//角色移动，获取键盘消息  子弹移动
void playerMove(int speed);
//创建子弹
void createBullte();
//子弹移动
//void bullteMove(int speed);
void BulletMove(int speed);
//设置敌机
void enemyHp(int i);
//创造敌机
void createEnemy();
//敌机移动
void enemyMove(int *speed);
//封装定时器
bool Timer(int ms, int id);
//打飞机
void shootPlane();
//玩家被攻击
void Attacked();
//游戏文字信息
void textDraw();
//播放背景音乐
void BGM();
//加载游戏结束页
void ShowEndScreen();