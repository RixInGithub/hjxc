/** hjxc - HiJinX in C (or "HiJinX Compiler" if you're boring)
 ** compiles only to nasm source code for now, sry
 **/

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
/*
	#define enableRaw() setMode(true)
	#define disableRaw() setMode(false)
*/

bool __modeSet = false;
#ifdef _WIN32
	#include <io.h>
	#include <conio.h>
	#include <windows.h>
	#define read _read

	volatile bool didCtrlC = false;
	DWORD origMode;

	void setMode(bool raw) {
		HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
		if(!(__modeSet))GetConsoleMode(hStdin,&origMode);__modeSet=true;
		if(!(raw)){SetConsoleMode(hStdin,origMode);return;}
		DWORD rawMode=origMode&~(ENABLE_ECHO_INPUT|ENABLE_LINE_INPUT|ENABLE_PROCESSED_INPUT);
		SetConsoleMode(hStdin,rawMode);
	}
	
	BOOL WINAPI handleCtrlC(DWORD t) {
		bool isCtrlC = ((t==CTRL_C_EVENT)||(t==CTRL_BREAK_EVENT));
		didCtrlC=((didCtrlC)||(isCtrlC));
		return(BOOL)isCtrlC;
	}
#else
	#include <unistd.h>
	#include <termios.h>
	#include <unistd.h>

	volatile sig_atomic_t didCtrlC = 0; // gohdahh!
	struct termios origMode;
	
	void setMode(bool raw) {
		struct termios rawMode;
		if(!(__modeSet))tcgetattr(STDIN_FILENO,&origMode);__modeSet=true;
		if (!(raw)){tcsetattr(STDIN_FILENO, TCSANOW, &origMode);return;}
		rawMode = origMode;
		rawMode.c_lflag &= ~(ICANON | ECHO);
		tcsetattr(STDIN_FILENO, TCSANOW, &rawMode);
	}
	
	void handleCtrlC(int sig) {
		didCtrlC = 1;
	}
	
	// dangerous chatgpt utils, keep out {
		bool _kbhit() {
			struct termios oldt, newt;
			int ch;
			int oldf;
			tcgetattr(STDIN_FILENO, &oldt);
			newt = oldt;
			newt.c_lflag &= ~(ICANON | ECHO);
			tcsetattr(STDIN_FILENO, TCSANOW, &newt);
			oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
			fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
			ch = getchar();
			tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
			fcntl(STDIN_FILENO, F_SETFL, oldf);
			if (ch != EOF) {
				ungetc(ch, stdin);
				return true;
			}
			return false;
		}

		int _getch() {
			struct termios oldt, newt;
			int ch;
			tcgetattr(STDIN_FILENO, &oldt);
			newt = oldt;
			newt.c_lflag &= ~(ICANON | ECHO);
			tcsetattr(STDIN_FILENO, TCSANOW, &newt);
			ch = getchar();
			tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
			return ch;
		}
	// } dangerous chatgpt utils end
#endif

int readchar(int fd){char*c=(char[]){-1,0};return(read(fd,c,1)==1)?c[0]:-1;}

int*getTermSize() {
	int*wh=malloc(sizeof(int)*2);
	wh[0]=wh[1]=0;
	setMode(true);
	printf("\x1b[18t");
	fflush(stdout);
	char*resp=malloc(sizeof(char));
	char c=0;
	int len = 0;
	while((c=readchar(STDIN_FILENO))!=-1){resp=realloc(resp,len+=sizeof(char));resp[len-1]=c;resp[len]=0;if(c=="t"[0])break;}
	setMode(false);
	// E[8;123456;123456t
	int count = 4;
	while(resp[count]!=";"[0])wh[1]=(wh[1]*10)+((resp[count++])-48);
	count++;
	while(resp[count]!=c)wh[0]=(wh[0]*10)+((resp[count++])-48);
	free(resp);
	return(wh);
}

// partially borrowed from funkey
char*bufs2Str(int b) {
	char*strs[]={"","\x1b[2J\x1b[H\x1b[?1049l","\x1b[?1049h\x1b[2J\x1b[H"};
	if(b>2)b=-1;
	if(b<0)b=0;
	return(strs)[b];
}

void switchBufs(int b) {printf("%s",bufs2Str(b));}
// partially borrowed from funkey

void toggleNum(int num, bool enabld) { // partially borrowed from hover, but most definitely borrowed from funkey
	printf("\x1b[?%d%c",num,104+(!(enabld)*4)); // if enabld is true, it will be h, else l
}

int handleFile(int*wh) {
	switchBufs(2);
	printf("%shehe i bet you didnt notice this sucka\n%s", bufs2Str(1), bufs2Str(2));
	printf("h?\n");
	bool picked = false;
	int len = 0;
	char**dir = jorkdir(".",&len);
	while(!((didCtrlC)||(picked))) {
		if (_kbhit()) {
			int c = _getch();
			if (c==224) { // the start of the arrow keys
				c=_getch();
				switch (c) {
					case 72: // up
						break;
					/*
						case 75: // left
							break;
						case 77: // right
							break;
					*/
					case 80: // down
						break;
					default: break;
				}
			}
		}
		picked=((picked)||(didCtrlC));
	}
	switchBufs(1);
	return 0;
}

int main(int argc, char**argv) {
	#ifdef _WIN32
		SetConsoleCtrlHandler(handleCtrlC,true);
	#else
		signal(SIGINT,handleCtrlC);
	#endif
	int*wh=getTermSize();
	// printf("%dx%d\n", wh[0], wh[1]);
	bool needsFile = argc<2;
	// bool needsC = argc<3;
	int res=0;
	if((needsFile)&&((res=handleFile(wh))!=0))return res-1;
	// if((needsC))
	// later suckas
	// wot
	
}