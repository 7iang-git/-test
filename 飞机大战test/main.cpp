#include<iostream>
#include<easyx.h>
#include<vector>
#include<string>
using namespace std;
//写在前面  1关于继承 2vector容器的部分  3矩形相撞算法
// 对应1敌机 2以及背景英雄敌机三类   
constexpr auto width = 800;
constexpr auto height = 1100;

//判断鼠标是否在需要反馈的位置
bool PointInRect(int x,int y, RECT&r)
{
	return(r.left <= x && x <=r.right && r.top<=y &&y<=r.bottom);
 }
//判断矩形相撞  即飞机相撞
bool RectCrashRect(RECT &r1,RECT &r2) {
	RECT r;
	r.left = r1.left - (r2.right - r2.left);
	r.right = r1.right;
	r.top = r1.top - (r2.bottom - r2.top);
	r.bottom = r1.bottom;
    return (r.left < r2.left && r2.left <= r.right && r.top <= r2.top && r2.top <= r.bottom);
}

//开始界面
void Welcome() {
	LPCSTR title = _T("飞机大战");
	LPCSTR tplay = _T("开始游戏");
	LPCSTR texit = _T("退出游戏");
	
	RECT tplayr, texitr;
	BeginBatchDraw();   //这一句和后面的end以及sleep起到防止字体闪烁的作用
	setbkcolor(WHITE);
	cleardevice(); 
	settextstyle(60, 0, _T("黑体"));
	settextcolor(BLACK);
	outtextxy(width / 2 - textwidth(title) / 2, height / 10,title);

	settextstyle(40, 0, _T("黑体"));
	tplayr.left = width / 2 - textwidth(tplay )/2;
	tplayr.right = tplayr.left + textwidth(tplay);
	tplayr.top = height/5*2.5;
	tplayr.bottom = tplayr.top + textheight(tplay);
   
	texitr.left = width / 2 - textwidth(texit) / 2;
	texitr.right = texitr.left + textwidth(texit);
	texitr.top = height / 5 * 3;
	texitr.bottom = texitr.top + textheight(texit);

	outtextxy(tplayr.left, tplayr.top, tplay);
	outtextxy(texitr.left, texitr.top, texit);
	
    EndBatchDraw();

	//循环  监视鼠标是否点击要反馈的位置(开始结束)
	while (1) {
		ExMessage mess;
		getmessage(&mess, EX_MOUSE);
		if (mess.lbutton) {
			if (PointInRect(mess.x, mess.y, tplayr))
			{return;}

			else if (PointInRect(mess.x, mess.y, texitr))
			{exit(0);}
		}
	}


	Sleep(100);
	
 }

//结束界面
void Over(unsigned long long &kill)
{
	TCHAR *str =new TCHAR[128];
	_stprintf_s(str,128,_T("击杀数:%llu"),kill);
	settextcolor(RED);
	outtextxy(width/2 - textwidth(str) / 2, height / 5, str);
	//返回enter键
	LPCTSTR info = _T("按enter返回");
	settextstyle(20, 0,_T("黑体"));
	outtextxy(750, height - textheight(info), info);
	while (1)
	{
		ExMessage mess;
		getmessage(&mess, EX_KEY);
        if(mess.vkcode==0x0D)
		{
			return;
		}

	}
}

//背景 敌机  英雄  子弹 

class BK
{
public:
	BK(IMAGE &img) 
		:img(img),  y(-height)
	{

	}
	void Show() {
		if (y == 0) { y = -height; }
			y+=4; 
			putimage(0, y, &img);
	}


private:
IMAGE &img;
	int y;  
};

class Hero
{
public:
	Hero(IMAGE& img)
		:img(img)
	{
		rect.left = width / 2 - img.getwidth() / 2; 
		rect.top = height - img.getheight();
		rect.right = rect.left + img.getwidth(); 
		rect.bottom = height; 
     }
	void Show()
	{
		putimage(rect.left, rect.top, &img);
     }
	void Control()
	{
		ExMessage mess;
		if (peekmessage(&mess, EX_MOUSE))
		{
			rect.left = mess.x - img.getwidth() / 2;
			rect.top = mess.y - img.getheight() / 2;
			rect.right = rect.left + img.getwidth();
			rect.bottom = rect.top + img.getheight();
		}
	}
	RECT& GetRect()  {return rect; }
private:
	IMAGE &img;
	RECT rect;
};

class Enemy
{
   public:
	   Enemy(IMAGE& img, int x)
		:img(img)
	   {
		rect.left = x;
		rect.right = rect.left + img.getwidth();
		rect.top = -img.getheight();
		rect.bottom = 0;
	   }
	    
	   bool Show() 
	   {

		 if (rect.top >= height) 
		 {
			return false;
		 }
		  rect.top += 4;
		  rect.bottom += 4;
		  putimage(rect.left, rect.top, &img);
		  return true;
	   }
	   RECT& GetRect() { return rect; }
   private:
	IMAGE& img;
	RECT rect;

};

bool AddEnemy(vector<Enemy*>& es, IMAGE& enemyimg)
{
	Enemy* e = new Enemy(enemyimg, abs(rand()) % (width - enemyimg.getwidth()));
	//判断生成的新敌机是否产生重叠
	for (auto& i : es)  //等价于传统写法  for (auto it = es.begin(); it != es.end(); ++it) {auto& i = *it;}
	{
		if (RectCrashRect(i->GetRect(), e->GetRect()))
		{
			delete e;
			return false;
		}
	}
	es.push_back(e);
	return true;
}

class Bullet
{
   public: Bullet(IMAGE &img, RECT pr)
	   :img(img) 
   {
	rect.left = pr.left + (pr.right - pr.left) / 2 - (img.getwidth()) / 2;
	rect.right = rect.left + img.getwidth();
	rect.top = pr.top - img.getheight();
	rect.bottom = rect.top + img.getheight();
    }
	  bool Show()
	  {
		  if (rect.bottom <= 0)
		  {
			  return false;
		  }
		  rect.top -= 2;
		  rect.bottom -=2;
		  putimage(rect.left, rect.top, &img);
		  return true;
	  }
	  RECT& GetRect() { return rect; }
    private:IMAGE img;
	   RECT rect;

};

//游戏函数
bool Play()
{
	setbkcolor(WHITE);
	cleardevice();
	bool is_play = true;
	unsigned long long kill = 0;

	IMAGE heroimg, enemyimg, bkimg, bulletimg;
	loadimage(&heroimg, _T("me1.png"));
	loadimage(&enemyimg, _T("enemy1.png"));
	loadimage(&bkimg, _T("bk2.png"), width, height * 2);
	loadimage(&bulletimg, _T("bullet1.png"));

	//背景 的加载
	BK bk = BK(bkimg);
	//英雄
	Hero hp = Hero(heroimg);
	//敌机   这是要学习的vector
	vector <Enemy*>es;
	vector<Bullet*> bs;
	int bsing=0; 
	
	//初始敌机数量
	for (int i = 0; i < 5; i++)
	{
		AddEnemy(es, enemyimg);
	}
	
	
	while (is_play)
	{
		bsing++;
		if (bsing == 30)
		{
			bsing = 0;
			bs.push_back(new Bullet(bulletimg, hp.GetRect()));
		}

		BeginBatchDraw();
		//背景刷新
		bk.Show();
		//英雄刷新
		Sleep(5);
		flushmessage();
		Sleep(2);
		hp.Control();
		hp.Show();
		
		for (auto &i : bs) 
		{
			 i->Show();
		}
		//敌机的刷新
		auto it = es.begin();  
		while (it != es.end())
		{
			if (RectCrashRect((*it)->GetRect(),hp.GetRect()))
			{
				is_play = false;

			}

			//子弹部分
			auto bit = bs.begin();
			while (bit != bs.end())
			{
				if (RectCrashRect((*bit)->GetRect(), (*it)->GetRect()))
				{
					delete(*it);
					es.erase(it); 
					it = es.begin();
					delete(*bit);
					bs.erase(bit);
					kill++;
					break;
				}
				else { bit++; }
			}
			
			if (!(*it)->Show())
			{
				delete (*it);
				it = es.erase(it);
			}
			it++;
		}
		

	
		//维持敌机数量为5
		for (int i = 0; i <(5-es.size()); i++)
		{
				AddEnemy(es, enemyimg);
		}
		
	
		
		EndBatchDraw();
		
	}
	Over(kill);
	return true;
}


int main() 
{


	//界面初始化
	initgraph(width, height, EX_SHOWCONSOLE);
	//游戏循环   因为要让窗口一直存在
	bool is_live = true;
	while (is_live)
	{
		Welcome();
		//Play
		is_live = Play(); 

	}


	return 0;
}