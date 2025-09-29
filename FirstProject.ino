#include <WiFi.h>
int led = 2;

void setup() {
  // put your setup code here, to run once:
  //串口设置
  Serial.begin(115200);
  Serial.println("Hello Arduino");
  
  //引脚模式设置
  pinMode(led, OUTPUT);

  //WiFi初始化
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  //开始扫描
  int num = WiFi.scanNetworks();
  
  //输出信息
  if(num < 0){
    Serial.println("扫描失败！");
  }else if(num == 0){
    Serial.println("未发现可用WiFi");
  }else{
    Serial.print("扫描到的网络数量：");
    Serial.println(num);
  }

}

void loop() {
  // put your main code here, to run repeatedly:
    digitalWrite(led, HIGH);
    delay(1000);
    digitalWrite(led, LOW);
    delay(1000*3);
}
