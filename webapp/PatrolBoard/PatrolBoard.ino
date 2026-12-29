// 교육용 LED와 16x2 LCD 전용
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2); // 실제 주소에 맞게 변경
char current = '?';
unsigned long lastMessage = 0;
void displayState(char s) {
  if (s == current) return; // 같은 명령이면 화면 유지
  current = s;
  digitalWrite(8, s == '1');
  digitalWrite(9, s == '2');
  lcd.setCursor(0,1);
  if(s == '1') lcd.print("RUNNING         ");
  else if(s == '2') lcd.print("STOP            ");
  else lcd.print("WAIT            ");
}
void setup(){
  pinMode(8,OUTPUT);
  pinMode(9,OUTPUT);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.print("AI FACTORY   01");
  displayState('0');
}
void loop(){
  while(Serial.available()){
    char c = Serial.read();
    if(c=='0'||c=='1'||c=='2'){
      lastMessage=millis();
      displayState(c);
    }
  }
  // 웹앱 신호가 2초 동안 없으면 두 LED 끄기
  if(millis()-lastMessage>=2000UL) displayState('0');
}
