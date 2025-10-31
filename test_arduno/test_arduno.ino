#include <Otto.h>
Otto Otto; // This is Otto!

#define LeftLeg 2
#define RightLeg 3
#define LeftFoot 4
#define RightFoot 5
#define Buzzer 13
const int A25Pin = 11; // 假设A25对应Arduino的引脚11
const int A26Pin = 12; // 假设A26对应Arduino的引脚12

void setup() {
  Otto.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true,
            Buzzer);       // Set the servo pins and Buzzer pin
  Otto.sing(S_connection); // Otto wake up!
  Otto.home();             // 初始化舵机角度
  // 初始化A25和A26为输入
  pinMode(A25Pin, INPUT);
  pinMode(A26Pin, INPUT);
}

void loop() {
  // 读取A25和A26的状态
  int A25State = digitalRead(A25Pin);
  int A26State = digitalRead(A26Pin);

  // 根据A25和A26的状态执行相应的动作
  if (A25State == HIGH && A26State == LOW) {
    // 当A25=1，A26=0，向前走
    Otto.walk(2, 1000, 1);
  } else if (A25State == LOW && A26State == HIGH) {
    // 当A25=0，A26=1，向后走
    Otto.walk(2, 1000, -1);
  } else if (A25State == HIGH && A26State == HIGH) {
    // 当A25=1，A26=1，播放快乐的声音
    Otto.sing(S_happy_short);

  } else if (A25State == LOW && A26State == LOW) {
    // 当A25=0，A26=0，执行返回家的动作
    Otto.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true,
              Buzzer); // Set the servo pins and Buzzer pin
    Otto.home();
  }
}
