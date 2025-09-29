#include <WiFi.h>
int led = 2;

void setup_WiFi(){
  const char* ssid = "OPPO Reno11 5G";
  const char* password = "lsyx106524";
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  WiFi.begin(ssid, password);

  Serial.println("正在尝试连接WiFi");
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n连接成功!");
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello Arduino");
  pinMode(led, OUTPUT);

  setup_WiFi();  
}

void loop() {
  // put your main code here, to run repeatedly:
    digitalWrite(led, HIGH);
    delay(1000);
    digitalWrite(led, LOW);
    delay(1000*60);
}
