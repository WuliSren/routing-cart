#include <Arduino.h>

// 定义蜂鸣器连接的引脚
const int buzzerPin1 = 32;
const int buzzerPin2 = 33;
int hasBuzzed = 0;
int hasBuzzed1 = 0;

// 定义左电机控制引脚
const int leftMotorPinB1 = 13; // 左电机 B-1A 控制引脚
const int leftMotorPinB2 = 14; // 左电机 B-2A 控制引脚

// 定义右电机控制引脚
const int rightMotorPinA1 = 15; // 右电机 A-1A 控制引脚
const int rightMotorPinA2 = 16; // 右电机 A-2A 控制引脚

// 定义电机速度，范围0-255
int motorSpeed1 = 160; 
int motorSpeed = 120;

//循迹红外引脚定义
const int TrackSensorLeftPin1  =  17;  //定义左边第一个循迹红外传感器引脚为A2,也就是 L1/17/X2
const int TrackSensorLeftPin2  =  18;  //定义左边第二个循迹红外传感器引脚为A1,也就是 L2/18/X1
const int TrackSensorRightPin1 =  19;  //定义右边第一个循迹红外传感器引脚为A3,也就是 R1/19/X3
const int TrackSensorRightPin2 =  21;  //定义右边第二个循迹红外传感器引脚为A4,也就是 R2/21/X4

//定义各个循迹红外引脚采集的数据的变量
int TrackSensorLeftValue1;
int TrackSensorLeftValue2;
int TrackSensorRightValue1;
int TrackSensorRightValue2;

//定义任务切换标志
int mark=0;
int key=0;



void setup() 
{
  // 设置蜂鸣器引脚为输出模式
  pinMode(buzzerPin1, OUTPUT);
  pinMode(buzzerPin2, OUTPUT);
  
  // 设置电机控制引脚为输出模式
  pinMode(leftMotorPinB1, OUTPUT);
  pinMode(leftMotorPinB2, OUTPUT);
  pinMode(rightMotorPinA1, OUTPUT);
  pinMode(rightMotorPinA2, OUTPUT);

  // 初始化电机控制引脚状态
  stopMotor();

   //定义按键接口为输入接口
 pinMode(key, INPUT_PULLUP);

   //调用按键扫描函数
  key_scan();


  // 设置蜂鸣器引脚为输出模式
  pinMode(buzzerPin1, OUTPUT);
  pinMode(buzzerPin2, OUTPUT);

  //定义四路循迹红外传感器为输入接口
  pinMode(TrackSensorLeftPin1, INPUT);
  pinMode(TrackSensorLeftPin2, INPUT);
  pinMode(TrackSensorRightPin1, INPUT);
  pinMode(TrackSensorRightPin2, INPUT);

  //四路循迹红外传感器初始化为高电平
  digitalWrite(TrackSensorLeftPin1, HIGH);
  digitalWrite(TrackSensorLeftPin2, HIGH);
  digitalWrite(TrackSensorRightPin1, HIGH);
  digitalWrite(TrackSensorRightPin2, HIGH);
}

bool stopped = false;  // 新增一个标志，用于记录是否已经停止过

void loop() 
{
    //检测到黑线时循迹模块相应的指示灯亮，端口电平为LOW
    //未检测到黑线时循迹模块相应的指示灯灭，端口电平为HIGH
    TrackSensorLeftValue1  = digitalRead(TrackSensorLeftPin1);
    TrackSensorLeftValue2  = digitalRead(TrackSensorLeftPin2);
    TrackSensorRightValue1 = digitalRead(TrackSensorRightPin1);
    TrackSensorRightValue2 = digitalRead(TrackSensorRightPin2);



if (digitalRead(key) == HIGH)
{
    if (TrackSensorLeftValue1 == LOW && TrackSensorLeftValue2 == LOW && TrackSensorRightValue1 == LOW && TrackSensorRightValue2 == LOW) 
    {
      mark++;
        if (!stopped) 
        {  // 如果还没有停止过
            stopMotor();
            delay(1000);
            stopped = true;  // 标记已经停止过
        }
        startforward();
        delay(1);
    } 
    else 
    {
        stopped = false;  // 恢复未停止状态
    }

 



 
 
 if(mark==1)
{
     if (hasBuzzed == 0)
     {  // 如果还没有响过
      digitalWrite(buzzerPin2, LOW);
      digitalWrite(buzzerPin1, HIGH);
      delay(500);
      digitalWrite(buzzerPin1, LOW);
      hasBuzzed++;  // 标记已经响过
     }
    
      
      if (TrackSensorLeftValue1 == LOW)
      {
          BIGforwardRight();
          stopLeft();
          delay(25);
      }
      else if (TrackSensorLeftValue1 == HIGH && TrackSensorLeftValue2 == LOW)
      {
          forwardRight();
          stopLeft();
          delay(25);
      }
      else if (TrackSensorLeftValue1 == HIGH && TrackSensorLeftValue2 == HIGH && TrackSensorRightValue1 == LOW)
      {
          forwardLeft();
          stopRight();
          delay(25);
      }
       else if (TrackSensorLeftValue1 == HIGH && TrackSensorLeftValue2 == HIGH && TrackSensorRightValue1 == HIGH && TrackSensorRightValue2 == LOW)
      {
          BIGforwardLeft();
          stopRight();
          delay(25);
      }
      else
      {
          forward();
          delay(25);
      }
}
      
      
      
      
      
      
      
      else
{
     if (hasBuzzed1 == 0)
     {  // 如果还没有响过
      digitalWrite(buzzerPin2, LOW);
      digitalWrite(buzzerPin1, HIGH);
      delay(500);
      digitalWrite(buzzerPin1, LOW);
      hasBuzzed1++;  // 标记已经响过
     }
     
      if (TrackSensorRightValue2 == LOW)
      {
          BIGforwardLeft();
          stopRight();
          delay(25);
      }
          
     else if (TrackSensorRightValue1 == LOW && TrackSensorRightValue2 == HIGH)
      {
          forwardLeft();
          stopRight();
          delay(25);
      }
      else if (TrackSensorLeftValue2 == LOW && TrackSensorRightValue1 == HIGH && TrackSensorRightValue2 == HIGH)
      {
          forwardRight();
          stopLeft();
          delay(25);
      }
      else if (TrackSensorLeftValue1 == LOW && TrackSensorLeftValue2 == HIGH && TrackSensorRightValue1 == HIGH && TrackSensorRightValue2 == HIGH)
      {
          BIGforwardRight();
          stopLeft();
          delay(25);
      }
      else if (TrackSensorLeftValue1 == LOW && TrackSensorLeftValue2 == LOW && TrackSensorRightValue1 == LOW && TrackSensorRightValue2 == HIGH||TrackSensorLeftValue1 == HIGH && TrackSensorLeftValue2 == HIGH && TrackSensorRightValue1 == HIGH && TrackSensorRightValue2 == HIGH)
      {
          BIGforwardRight();
          stopLeft();
          delay(25);
      }
      else
      {
          forward();
          delay(25);
      }

   }
}



else
{
        if (TrackSensorLeftValue1 == HIGH && TrackSensorLeftValue2 == LOW && TrackSensorRightValue1 == HIGH && TrackSensorRightValue2 == HIGH)
      {
          forwardRight();
          stopLeft();
          delay(25);
      }
      else if (TrackSensorLeftValue1 == LOW && TrackSensorLeftValue2 == HIGH && TrackSensorRightValue1 == HIGH && TrackSensorRightValue2 == HIGH)
      {
          forwardRight();
          stopLeft();
          delay(25);
      }
      else if (TrackSensorLeftValue1 == HIGH && TrackSensorLeftValue2 == HIGH && TrackSensorRightValue1 == LOW && TrackSensorRightValue2 == HIGH)
      {
          forwardLeft();
          stopRight();
          delay(25);
      }
      else if (TrackSensorLeftValue1 == HIGH && TrackSensorLeftValue2 == HIGH && TrackSensorRightValue1 == HIGH && TrackSensorRightValue2 == LOW)
      {
          forwardLeft();
          stopRight();
          delay(25);
      }
      else
      {
          forward();
          delay(25);
      }
}
}



void key_scan()
{
  while (digitalRead(key));       //当按键没有被按下一直循环
  while (!digitalRead(key))       //当按键被按下时
  {
    delay(10);                    //延时10ms
    if (digitalRead(key)  ==  LOW)//第二次判断按键是否被按下
    {
      delay(100);
      while (!digitalRead(key));  //判断按键是否被松开
    }
  }
}





// 控制左电机正转
void forwardLeft() {
  digitalWrite(leftMotorPinB1, HIGH);
  digitalWrite(leftMotorPinB2, LOW);
  analogWrite(leftMotorPinB1, motorSpeed);
  analogWrite(leftMotorPinB2, 0);
}


// 控制左电机大正转
void BIGforwardLeft() {
  digitalWrite(leftMotorPinB1, HIGH);
  digitalWrite(leftMotorPinB2, LOW);
  analogWrite(leftMotorPinB1, motorSpeed1);
  analogWrite(leftMotorPinB2, 0);
}

// 控制右电机正转
void forwardRight() 
{
  digitalWrite(rightMotorPinA1, HIGH);
  digitalWrite(rightMotorPinA2, LOW);
  analogWrite(rightMotorPinA1, motorSpeed);
  analogWrite(rightMotorPinA2, 0);
}

// 控制右电机大正转
void BIGforwardRight() 
{
  digitalWrite(rightMotorPinA1, HIGH);
  digitalWrite(rightMotorPinA2, LOW);
  analogWrite(rightMotorPinA1, motorSpeed1);
  analogWrite(rightMotorPinA2, 0);
}

// 控制所有电机正转
void forward() 
{
  digitalWrite(rightMotorPinA1, HIGH);
  digitalWrite(rightMotorPinA2, LOW);
  analogWrite(rightMotorPinA1, motorSpeed);
  analogWrite(rightMotorPinA2, 0);
  digitalWrite(leftMotorPinB1, HIGH);
  digitalWrite(leftMotorPinB2, LOW);
  analogWrite(leftMotorPinB1, motorSpeed);
  analogWrite(leftMotorPinB2, 0);
}

// 控制所有电机正转
void startforward() 
{
  digitalWrite(rightMotorPinA1, HIGH);
  digitalWrite(rightMotorPinA2, LOW);
  analogWrite(rightMotorPinA1, motorSpeed1);
  analogWrite(rightMotorPinA2, 0);
  digitalWrite(leftMotorPinB1, HIGH);
  digitalWrite(leftMotorPinB2, LOW);
  analogWrite(leftMotorPinB1, motorSpeed1);
  analogWrite(leftMotorPinB2, 0);
}






// 控制左电机反转
void backwardLeft() 
{
  digitalWrite(leftMotorPinB1, LOW);
  digitalWrite(leftMotorPinB2, HIGH);
  analogWrite(leftMotorPinB1, 0);
  analogWrite(leftMotorPinB2, motorSpeed);
}

// 控制右电机反转
void backwardRight() 
{
  digitalWrite(rightMotorPinA1, LOW);
  digitalWrite(rightMotorPinA2, HIGH);
  analogWrite(rightMotorPinA1, 0);
  analogWrite(rightMotorPinA2, motorSpeed);
}

// 控制所有电机反转
void backward() 
{
  digitalWrite(rightMotorPinA1, LOW);
  digitalWrite(rightMotorPinA2, HIGH);
  analogWrite(rightMotorPinA1, 0);
  analogWrite(rightMotorPinA2, motorSpeed);
  digitalWrite(leftMotorPinB1, LOW);
  digitalWrite(leftMotorPinB2, HIGH);
  analogWrite(leftMotorPinB1, 0);
  analogWrite(leftMotorPinB2, motorSpeed);
}





// 停止左电机
void stopLeft() 
{
  digitalWrite(leftMotorPinB1, LOW);
  digitalWrite(leftMotorPinB2, LOW);
  analogWrite(leftMotorPinB1, 0);
  analogWrite(leftMotorPinB2, 0);
}

// 停止右电机
void stopRight() 
{
  digitalWrite(rightMotorPinA1, LOW);
  digitalWrite(rightMotorPinA2, LOW);
  analogWrite(rightMotorPinA1, 0);
  analogWrite(rightMotorPinA2, 0);
}

// 停止所有电机
void stopMotor() 
{
  stopLeft();
  stopRight();
}
