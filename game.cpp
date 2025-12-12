#include<iostream>
#include<termios.h>
#include<unistd.h>
#include<string>
#include<fcntl.h>
#include<sys/ioctl.h>

void termInit(){
  termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;

  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  


  int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
  fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
  
    
}

int getcharacter(){
  char c;
  if(read(STDIN_FILENO, &c, 1) == 1) return c;
  return -1;

}

class Bar{
  public:
    int position;
    int bott;
    
    Bar(int w, int h){
      position = (w/2)-3;
      bott = h - 10;
      
    }

    void draw(int col){
      if(position < 0){
        position = 0;
      }
      else if(position > col-7){
        position = col-7;
      }
      std::cout << "\x1B[" << bott << ";" << (position + 1) <<"H";
      std::cout << "-------";
    }
    void moveLeft(){
      position = position - 1;
      
    }
    void moveRight(){
      position = position + 1;
      
    }

};

int counter(int curr){
  if(curr == 1) curr--;
  else curr = 1;
  return curr;
}
int main(){
  termInit();
  winsize w;
  
  ioctl(STDIN_FILENO, TIOCGWINSZ, &w);
  
  int col = w.ws_col;
  int hei = w.ws_row;
  
  Bar bar(col, hei);
  int curr = 1;

  while(true){
    std::cout << "\x1B[2J\x1B[H";
    curr = counter(curr);
    if(curr) std::cout << "\x1B[1mHello World\n";
    bar.draw(col);
    int key = getcharacter();
    std::cout.flush();

    if(key != -1){
      if(key == 'a'){
        bar.moveLeft();
      }
      else if (key == 'd') {
        bar.moveRight();
      }
      else if (key == 'q'){
        break;
      }
    }
    usleep(16000); 
  }
  return 0;
}
