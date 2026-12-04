//音センサー光センサー
#include <Wire.h>
const int MIC_PIN = A0;
const int CDS_PINL = A2;
const int CDS_PINR = A1;
const int BUZZER_PIN = 3;
const int IN1 = 10;  //左　前
const int IN2 = 9;  //後ろ
const int IN3 = 5;  //右
const int IN4 = 6;  //後ろ
const int speed = 180;
int val;
int16_t ax;  //符号付き整数を格納する16ビットの変数型の設定
int16_t ay;
int16_t gx;  //符号付き整数を格納する16ビットの変数型の設定
int16_t gy;
float axg;
float ayg;
float lastGxf;
float gxf;
float median;
float value;
float deviation;
float rightC;
float leftC;

enum Direction { GO,
                 BACK,
                 RIGHT,
                 LEFT,
                 STOP };
Direction dir = STOP;
enum Sound {
  guragura,
  bikkuri
};

void acc() {
  Wire.beginTransmission(0x68);      //アドレス0x68指定でMPU-6050を選択、送信処理開始
  Wire.write(0x3B);                  //ACCEL_XOUT_Hレジスタのアドレス指定
  Wire.endTransmission(false);       //false設定で接続維持
  Wire.requestFrom(0x68, 14, true);  //MPU-6050に対して14byte分データを要求、I2Cバス開放
  //シフト演算と論理和で16bitのデータを変数に格納
  //ax～gzまで、16bit(2byte) × 7 = 14byte
  ax = Wire.read() << 8 | Wire.read();  //x軸の加速度の読み取り 16bit
  ay = Wire.read() << 8 | Wire.read();  //y軸の加速度の読み取り 16bit
  gx = Wire.read() << 8 | Wire.read();  //x軸の角速度の読み取り 16bit
  gy = Wire.read() << 8 | Wire.read();  //y軸の角速度の読み取り 16bit
  axg = ax / 16384.0;
  ayg = ay / 16384.0;
  gxf = gx / 131.0;
  lastGxf = gxf;
  Serial.print(axg);
  Serial.print(" g,  ");  //1LSBを加速度(G)に換算してシリアルモニタに表示
  Serial.print(ayg);
  Serial.print(" g,  ");  //1LSBを加速度(G)に換算してシリアルモニタに表示
  Serial.print(gxf);
  Serial.println(" deg/s,  ");  //1LSBを角速度(deg/s)に換算してシリアルモニタに表示
}

void emote() {
  acc();
  float th = 20.0;
  if (abs(lastGxf) - abs(gxf) > th) {
    Serial.println("--------------vv^ww^----");
    music(guragura);
  }
}

void mic() {
  Serial.print("MIC volue→→");
  value = analogRead(MIC_PIN);
  deviation = median - value;
  //Serial.print(value);
  Serial.print("\t");
  Serial.print(deviation);
  //Serial.print("\t");
  //Serial.println(median);
  if (abs(deviation) > 100) {
    Serial.print("--BIG Voice--");
    delay(500);
    music(bikkuri);
  }
  Serial.print("\t");
}

void cds() {
  //明るいと値は小さくなる
  rightC = analogRead(CDS_PINR);
  leftC = analogRead(CDS_PINL);
  float th = 40.0;  //Threshold
  Serial.print("Cds direction→→");
  if (rightC < leftC - th && leftC < rightC - th) {
    dir = GO;
    Serial.print("GO");
  } else if (rightC < leftC - th) {
    dir = RIGHT;
    Serial.print("RIGHT");
  } else if (leftC < rightC - th) {
    dir = LEFT;
    Serial.print("LEFT");
  } else if (rightC < -(th + 5) && leftC < -(th + 5)) {
    dir = GO;
    Serial.print("GO");
  } else {
    dir = STOP;
    Serial.print("other");
  }
  Serial.print(rightC);
  Serial.print("___");
  Serial.print(leftC);
  Serial.print("___");
  Serial.println(rightC - leftC);
  //Serial.println("");
}

void move(Direction direction, bool spin) {
  if (!spin) {
    switch (direction) {
      case GO:
        Serial.println("GO");
        analogWrite(IN1, speed);
        analogWrite(IN2, 0);
        analogWrite(IN3, speed);
        analogWrite(IN4, 0);
        break;
      case BACK:
        Serial.println("BACK");
        analogWrite(IN1, 0);
        analogWrite(IN2, speed);
        analogWrite(IN3, 0);
        analogWrite(IN4, speed);
        break;
      case RIGHT:
        Serial.println("RIGHT");
        analogWrite(IN1, speed);
        analogWrite(IN2, 0);
        analogWrite(IN3, 0);
        analogWrite(IN4, speed);
        break;
      case LEFT:
        Serial.println("LEFT");
        analogWrite(IN1, 0);
        analogWrite(IN2, speed);
        analogWrite(IN3, speed);
        analogWrite(IN4, 0);
        break;
      case STOP:
        Serial.println("STOP");
        analogWrite(IN1, 0);
        analogWrite(IN2, 0);
        analogWrite(IN3, 0);
        analogWrite(IN4, 0);
        break;
    }
  } else {
    int th = 80;
    switch (direction) {
      case GO:
        Serial.println("GO");
        analogWrite(IN1, speed);
        analogWrite(IN2, 0);
        analogWrite(IN3, speed);
        analogWrite(IN4, 0);
        break;
      case BACK:
        Serial.println("BACK");
        analogWrite(IN1, 0);
        analogWrite(IN2, speed);
        analogWrite(IN3, 0);
        analogWrite(IN4, speed);
        break;
      case RIGHT:
        Serial.println("RIGHT");
        analogWrite(IN1, speed);
        analogWrite(IN2, 0);
        analogWrite(IN3, speed - th);
        analogWrite(IN4, 0);
        break;
      case LEFT:
        Serial.println("LEFT");
        analogWrite(IN1, speed - (th + 30));
        analogWrite(IN2, 0);
        analogWrite(IN3, speed);
        analogWrite(IN4, 0);
        break;
      case STOP:
        Serial.println("STOP");
        analogWrite(IN1, 0);
        analogWrite(IN2, 0);
        analogWrite(IN3, 0);
        analogWrite(IN4, 0);
        break;
    }
  }
}

void reception() {
  if (Serial.available() > 0) {  // 入力された文字が何バイトか調べその回数分繰り返す
    val = Serial.read();         // 1バイト分のデータを読み取る
    Serial.print("Input Number: ");
    Serial.println(val);
  }
}

void control(bool isRx) {
  if (!isRx) {
    emote();
    mic();
    cds();
    move(dir, true);
  } else {  //シリアル受信
    cds();
    reception();
    switch (val) {  //1 : 49
      case 49:
        move(GO, true);
        break;
      case 50:
        move(BACK, true);
        break;
      case 51:
        move(RIGHT, true);
        break;
      case 52:
        move(LEFT, true);
        break;
      case 48:
        move(STOP, true);
        break;
    }
  }
}

void music(Sound sound) {
  switch (sound) {
    case guragura:
      //降った時
      tone(BUZZER_PIN, 330, 100);
      delay(200);
      tone(BUZZER_PIN, 554, 100);
      delay(200);
      tone(BUZZER_PIN, 330, 100);
      delay(200);
      tone(BUZZER_PIN, 554, 100);
      delay(200);
      break;
    case bikkuri:
      //びっくり
      tone(BUZZER_PIN, 330, 100);
      delay(100);
      tone(BUZZER_PIN, 330, 100);
      delay(100);
      break;
  }
}

void setup() {
  Serial.begin(115200);

  Wire.begin();  //I2C通信開始
  // センサ開始動作
  Wire.beginTransmission(0x68);  //アドレス0x68指定でMPU-6050を選択、送信処理開始
  Wire.write(0x6B);              //MPU6050_PWR_MGMT_1レジスタのアドレス指定
  Wire.write(0x00);              //0を書き込むことでセンサ動作開始
  Wire.endTransmission();        //スレーブデバイスに対する送信を完了

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  for (int i = 0; i < 20; i++) {
    median += analogRead(MIC_PIN);
    delay(10);
  }

  median /= 20;
  Serial.print("median--- ");
  Serial.print(median);
  Serial.println(" ---");
  delay(1000);

  music(bikkuri);
}

void loop() {
  control(false);
  delay(50);
}
