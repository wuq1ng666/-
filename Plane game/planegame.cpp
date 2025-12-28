#define _CRT_SECURE_NO_WARNINGS 1
#include"planegame.h"
//把图片加载进程序
IMAGE bk1;//背景图片
IMAGE bk2;//背景图片
IMAGE img_role[2];//玩家飞机图片
IMAGE img_bull[2];//子弹图片
IMAGE img_enemy[2][2];//敌方飞机图片
IMAGE img_dieplane[2];//玩家飞机死亡图片

//游戏都是 数据在交换 三个节点 定义 初始化 0,1,2 实现
bool isExpolde = false; // 飞机是否爆炸
bool isFirstPress = true;
int level = 1;
int speed = ENEMY_SPEED;
//飞机 子弹
struct Plane
{
	int x;
	int y;
	bool live;//是否死亡
	int width;
	int height;
	int hp;//敌机血量
	int type;//敌机类型
	int score;//得分
}player, bull[BULLET_NUM], enemy[ENEMY_NUM];

volatile BOOL g_switch_to_music2 = FALSE;

//初始化
void loadImg()
{
	//初始化图片，背景图片
	//loadimage(&bk1, "./Resource/images/背景.png");
	//loadimage(&bk2, "./Resource/images/bg2.png", 591, 864);
	//loadimage(&bk1, "./Resource/images/bg2.png", 591, 864);//正经的图
	//飞机图片
	loadimage(&img_role[0], "./Resource/images/飞机1.png");//掩码图
	loadimage(&img_role[1], "./Resource/images/飞机2.png");//原图
	//子弹图片
	loadimage(&img_bull[0], "./Resource/images/子弹1.png");//掩码图
	loadimage(&img_bull[1], "./Resource/images/子弹2.png");//原图
	//初始化敌机图片  二维数组
	//敌机图片  大敌机 00 01      小敌机 10 11
	loadimage(&img_enemy[0][0], "./Resource/images/大敌机1.png");//掩码图
	loadimage(&img_enemy[0][1], "./Resource/images/大敌机2.png");//原图
	loadimage(&img_enemy[1][0], "./Resource/images/小敌机1.png");//掩码图
	loadimage(&img_enemy[1][1], "./Resource/images/小敌机2.png");//原图
	//加载玩家飞机死亡图片
	loadimage(&img_dieplane[0], "./Resource/images/飞机死亡1.png");//掩码图
	loadimage(&img_dieplane[1], "./Resource/images/飞机死亡2.png");//原图
}


//加载游戏主界面
void ShowStartScreen() {
	loadimage(&bk2, "./Resource/images/bg2.png", 591, 864);
	loadImg();//先初始化

	while (1) {
		putimage(0, 0, &bk2);
		setbkmode(TRANSPARENT);
		settextcolor(WHITE);
		settextstyle(40, 20, "黑体");
		outtextxy(125, 400, "按Enter键开始游戏");
		settextcolor(WHITE);
		settextstyle(80, 30, "华文行楷");
		outtextxy(160, 250, "飞机大战");
		settextstyle(20, 10, "黑体");
		outtextxy(180, 600, "制作人：孔令安、吴清正");
		FlushBatchDraw();
		if (GetAsyncKeyState(VK_RETURN)) {
			/*loadimage(&bk2, "./Resource/images/背景1.png",591,864);*/

			break;
		}
		Sleep(10);
	}
}



//生产敌机
void enemyHp(int i)
{
	int flag = rand() % 10;
	if (flag >= 0 && flag <= 2)//产生大飞机
	{
		enemy[i].type = BIG;
		enemy[i].hp = BIG_PH;
		enemy[i].width = BIG_WIDTH;
		enemy[i].height = BIG_HEIGHT;
	}
	else//小飞机
	{
		enemy[i].type = SMALL;
		enemy[i].hp = SMALL_PH;
		enemy[i].width = SMALL_WIDTH;
		enemy[i].height = SMALL_HEIGHT;
	}
}

//飞机初始化
void gameInit()
{
	player.x = WIDTH / 2 - PLAN_WIDTH / 2;
	player.y = HEIGHT - 120;
	player.width = PLAN_WIDTH;
	player.height = PLAN_HEIGHT;
	player.live = true;//true代表活着，false代表死亡
	player.hp = 10;
	player.score = 0;
	//printf("%d", player.hp);
	//初始化子弹
	for (int i = 0; i < BULLET_NUM; i++)
	{
		bull[i].x = 0;
		bull[i].y = 0;
		bull[i].width = BULLET_WIDTH;
		bull[i].height = BULLET_HEIGHT;
		bull[i].live = false;
	}
	//初始化敌机
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		//没有敌机
		enemy[i].live = false;
		//生产飞机
		enemyHp(i);
	}
	////测试代码
	//enemy[0].live = true;
	//enemy[0].y = 10;
	//enemy[0].x = 10;
}


//在画幕，绘制图片
void gameDraw()
{
	loadImg();//先初始化
	//贴图
	putimage(0, 0, &bk1);
	//贴玩家飞机  去掉透明背景的二进制  白色的，黑色的去不掉  
	// 绘制玩家飞机
		//透明贴图技术：用掩码图和原图做一个颜色的二进制操作
	if (!isExpolde)
	{
		putimage(player.x, player.y, &img_role[0], NOTSRCERASE);
		putimage(player.x, player.y, &img_role[1], SRCINVERT);
	}

	//贴子弹
	for (int i = 0; i < BULLET_NUM; i++)
	{//子弹活着往上贴
		if (bull[i].live)
		{
			putimage(bull[i].x, bull[i].y, &img_bull[0], NOTSRCERASE);
			putimage(bull[i].x, bull[i].y, &img_bull[1], SRCINVERT);
		}
	}
	//绘制敌机
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		//如果有敌机
		if (enemy[i].live)
		{
			if (enemy[i].type == BIG)
			{
				//绘制大敌机
				putimage(enemy[i].x, enemy[i].y, &img_enemy[0][0], NOTSRCERASE);
				putimage(enemy[i].x, enemy[i].y, &img_enemy[0][1], SRCINVERT);

			}
			else
			{
				//绘制小敌机
				putimage(enemy[i].x, enemy[i].y, &img_enemy[1][0], NOTSRCERASE);
				putimage(enemy[i].x, enemy[i].y, &img_enemy[1][1], SRCINVERT);
			}
		}
	}

}


//生产一个子弹
void createBullte()
{
	for (int i = 0; i < BULLET_NUM; i++)
	{
		if (!bull[i].live)
		{
			bull[i].x = player.x + player.width / 2 - bull[i].width / 2;
			bull[i].y = player.y;
			bull[i].live = true;
			//产生了一个子弹 跳出循环
			break;


		}
	}
}


//子弹移动
void BulletMove(int speed)
{

	for (int i = 0; i < BULLET_NUM; i++)
	{
		if (bull[i].live)
		{
			bull[i].y -= speed;//子弹向上
			if (bull[i].y < 0)
			{
				bull[i].live = false;
			}
		}
	}

}


//生产敌机
void createEnemy()
{
	for (int i = 0; i < ENEMY_NUM; i++)
	{   //没有敌机在生产敌机
		if (!enemy[i].live)
		{
			//x是随机的
			enemy[i].x = rand() % (WIDTH - 60);
			enemy[i].y = 0;
			enemy[i].live = true;
			enemyHp(i);//重置敌机HP
			//产生了一个敌机  跳出循环
			break;
		}
	}
}


//敌机移动
void enemyMove(int* speed)
{
	static int lastSpeedUpScore = 0;
	int scoreGap = player.score - lastSpeedUpScore;
	if (scoreGap >= 50) {
		level++;
		*speed = ENEMY_SPEED + level - 1;
		lastSpeedUpScore += 50;
	}
	//printf("%d %d %d\n", scoreGap,times,*speed);
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (enemy[i].live)
		{
			//飞机的移动
			enemy[i].y += *speed;
			//判断是否出界
			if (enemy[i].y > HEIGHT)
			{
				enemy[i].live = false;
				if (enemy[i].type == BIG) {
					player.hp -= BIG_PH;

				}
				else if (enemy[i].type == SMALL) {
					player.hp -= SMALL_PH;
				}
				if (player.hp <= 0)
				{
					isExpolde = true;
				}
			}
		}
	}


}


// 玩家移动
//角色移动，获取键盘消息，上下左右 空格发射子弹
void playerMove(int speed)
{
	//操作键盘  键盘事件
	//键盘事件 GetAsyncKeyState   非阻塞函数，会非常流畅
	//如果要检查字母按键，必须用大写，这样大写小写都可以检测到，如果用小写一个也检测不到
	if (GetAsyncKeyState(VK_UP) || GetAsyncKeyState('W'))//上键VK_UP
	{
		//界定条件
		if (player.y > 0)
		{
			player.y -= speed;
		}
	}
	if (GetAsyncKeyState(VK_DOWN) || GetAsyncKeyState('S'))//下键VK_UP
	{
		//界定条件
		if (player.y + PLAN_HEIGHT < HEIGHT)
		{
			player.y += speed;
		}
	}
	if (GetAsyncKeyState(VK_LEFT) || GetAsyncKeyState('A'))//左键VK_UP
	{
		//界定条件
		if (player.x + PLAN_WIDTH / 2 > 0)
		{
			player.x -= speed;
		}
	}
	if (GetAsyncKeyState(VK_RIGHT) || GetAsyncKeyState('D'))//右键VK_UP
	{
		//界定条件
		if (player.x + PLAN_WIDTH / 2 < WIDTH)
		{
			player.x += speed;
		}
	}
	static DWORD lastFireTime = 0;
	DWORD now = GetTickCount();
	//如果按了空格，要生产一枚子弹
	if (GetAsyncKeyState(VK_SPACE)) {
		if (isFirstPress) {
			createBullte();
			isFirstPress = false;
			lastFireTime = now;
		}
		else {
			if (now - lastFireTime >= 300) {
				createBullte();
				lastFireTime = now;
			}
		}
	}
	else {
		isFirstPress = true;
	}
}


void shootPlane()
{
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (!enemy[i].live)
		{
			continue;
		}
		for (int j = 0; j < BULLET_NUM; j++)
		{
			if (!bull[j].live)
			{
				continue;
			}
			if (bull[j].x + bull[j].width > enemy[i].x && bull[j].x<enemy[i].x + enemy[i].width
				&& bull[j].y + bull[j].height>enemy[i].y && bull[j].y < enemy[i].y + enemy[i].height)
			{
				bull[j].live = false;//满足条件，子弹消失
				enemy[i].hp--;
			}
		}
		if (enemy[i].hp <= 0)//满足条件，敌机消失，得分
		{

			if (enemy[i].type == BIG)
			{
				player.score += BIG_PH;
			}
			else
			{
				player.score += SMALL_PH;
			}
			enemy[i].live = false;

			//printf("%d", player.score);//测试函数
		}
	}
}


void Attacked()
{
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (!enemy[i].live)
		{
			continue;
		}
		if (player.x + player.width - 20 > enemy[i].x && player.x + 20 < enemy[i].x + enemy[i].width
			&& player.y + player.height - 20 > enemy[i].y && player.y + 20 < enemy[i].y + enemy[i].height)
		{

			enemy[i].hp--;
			player.hp--;
			//mciSendString(_T("open ./man.mp3 alias man"), NULL, 0, NULL);//播放音乐
			//mciSendString(_T("open man.mp3 type mpegvideo alias man"), NULL, 0, NULL);
			mciSendString(_T("play man"), NULL, 0, NULL);

			//mciSendString(_T("stop man"), NULL, 0, NULL);//播放音乐
			//mciSendString(_T("close man"), NULL, 0, NULL);

			//printf("%d", player.hp);//测试函数
			if (enemy[i].hp <= 0)
			{
				if (enemy[i].type == BIG)
				{
					player.score += BIG_PH;
				}
				else
				{
					player.score += SMALL_PH;
				}
				enemy[i].live = false;
				//printf("%d", player.score);//测试函数
			}
			if (player.hp <= 0)
			{
				isExpolde = true;
			}

		}
	}
}
void textDraw()
{
	char hp[10];
	char sco[10];
	char lev[3];
	sprintf(hp, "%d", player.hp);
	sprintf(sco, "%d", player.score);
	sprintf(lev, "%d", level);

	settextstyle(20, 10, "黑体");//设置字体
	settextcolor(BLACK);//设置颜色
	setbkmode(NULL);//清空文字背景

	outtextxy(0, 0, "玩家血量：");
	outtextxy(100, 0, hp);

	outtextxy(0, 25, "玩家得分：");
	outtextxy(100, 25, sco);

	outtextxy(0, 50, "等级:");
	outtextxy(60, 50, lev);
	FlushBatchDraw();
}

void BGM()
{
	//打开音乐，播放音乐  alias取别名 repeat重复播放
	//mciSendString(_T("open ./Resource/images/bgm.mp3 alias BGM"), NULL, 0, NULL);//播放音乐
	mciSendString(_T("open ./bgm.mp3 alias BGM"), NULL, 0, NULL);//播放音乐
	mciSendString(_T("play BGM repeat"), NULL, 0, NULL);//循环播放

	//错误代码无法播放声音
	//mciSendString("open ./images/game_music.mp3 BGM", NULL, 0, NULL);//向多媒体设备接口(mci)发送(send)一个字符串(string)
	//mciSendString("play BGM repeat", NULL, 0, NULL);

}



//定时器的原理  
bool Timer(int ms, int id)
{
	static DWORD t[10];
	if (clock() - t[id] > ms)//clock返回当前毫秒数
	{
		//生产敌机
		t[id] = clock();
		return true;
	}
	return false;
}

//加载游戏结束页
void ShowEndScreen() {

	mciSendString(_T("open ./啊.mp3 alias a"), NULL, 0, NULL);//播放音乐
	mciSendString(_T("play a "), NULL, 0, NULL);
	loadImg();//先初始化
	settextcolor(RED);
	settextstyle(40, 20, "黑体");
	while (1) {
		cleardevice();
		putimage(0, 0, &bk2);
		putimage(player.x, player.y, &img_dieplane[0], NOTSRCERASE);
		putimage(player.x, player.y, &img_dieplane[1], SRCINVERT);
		setbkmode(TRANSPARENT);
		char sco[10];
		sprintf(sco, "%d", player.score);
		outtextxy(230, 340, "坠机了");
		outtextxy(140, 420, "肘巴羊最终得分：");
		outtextxy(440, 420, sco);
		outtextxy(140, 500, "按ESC键退出游戏");
		FlushBatchDraw();
		if (GetAsyncKeyState(VK_ESCAPE)) {
			break;
		}
		Sleep(10);
	}
}



int main()
{
































	loadimage(&bk1, "./Resource/images/bg2.png", 591, 864);//bk1初始化为正经的图


	BOOL switched1 = false;
	BOOL switched2 = false;

	////创建一个图形窗口
	////SHOWCONSOLE  在输出图形函数的同时，把printf函数窗口也显示出来，方便对比界面看数据
	initgraph(WIDTH, HEIGHT, SHOWCONSOLE);
	//双缓存机制  主要破解程序一闪一闪的
	gameInit();
	//mciSendString(_T("open ./l.mp3 alias music1"), NULL, 0, NULL);//播放音乐
	mciSendString(_T("open l.mp3 type mpegvideo alias music1"), NULL, 0, NULL);

	//// 设置时间格式

	mciSendString(TEXT("set music1 time format milliseconds"), NULL, 0, NULL);
	// 跳转到30秒并开始播放
	mciSendString(_T("seek music1 to 30000"), NULL, 0, NULL);
	// 设置时间单位为毫秒（可选，但更清晰）
	mciSendString(_T("play music1"), NULL, 0, NULL);



	// 主循环：检查当前位置


	BeginBatchDraw();


	ShowStartScreen();

	DWORD start_time = GetTickCount(); // 记录开始时间
	// ...
	DWORD now_time = GetTickCount();


	while (1)
	{
		now_time = GetTickCount();
		if (!switched1 && (now_time - start_time) >= 10000) {
			// 停止并关闭音乐1
			loadimage(&bk1, "./Resource/images/bg.png", 591, 864);//bk1初始化为老大的图
			putimage(0, 0, &bk1);

			mciSendString(_T("stop music1"), NULL, 0, NULL);
			mciSendString(_T("close music1"), NULL, 0, NULL);

			mciSendString(_T("open man.mp3 type mpegvideo alias music3"), NULL, 0, NULL);
			mciSendString(_T("set music3 time format milliseconds"), NULL, 0, NULL);
			mciSendString(_T("play music3 from 1000"), NULL, 0, NULL);

			settextcolor(RED);
			settextstyle(80, 40, "黑体");
			outtextxy(150, 340, "难度升级");
			outtextxy(150, 540, "小心坠机");
			FlushBatchDraw();
			Sleep(1500);


			/*mciSendString(_T("open bgm.mp3 type mpegvideo alias music2"), NULL, 0, NULL);
			mciSendString(_T("play music2 repeat"), NULL, 0, NULL);*/
			switched1 = true;
		}
		if(!switched2 && (now_time - start_time) >= 10000) {
			// 停止并关闭音乐2
			mciSendString(_T("stop music3"), NULL, 0, NULL);
			mciSendString(_T("close music3"), NULL, 0, NULL);
			// 打开并播放音乐MAN

			mciSendString(_T("open bgm.mp3 type mpegvideo alias music2"), NULL, 0, NULL);
			mciSendString(_T("play music2 repeat"), NULL, 0, NULL);
			switched2 = true;
		}
		gameDraw();
		textDraw();
		FlushBatchDraw();//刷新
		playerMove(PLAYER_SPEED);
		//子弹移动
		BulletMove(BULLET_SPEED);

		//在main函数中 都封装函数
		//使敌机随机出现
		if (Timer(500, 0))
		{
			createEnemy();
		}

		if (Timer(50, 2))
		{
			enemyMove(&speed);
		}

		shootPlane();
		Attacked();
		if (isExpolde) {
			break;
		}
		Sleep(10);
	}
	ShowEndScreen();
	EndBatchDraw();
	closegraph();
	return 0;

}

