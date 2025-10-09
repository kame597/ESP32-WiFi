#include <WiFi.h>
#include <PubSubClient.h>

int checkLight = 2;

//用于显示是否正常工作的闪烁检验
void CheckLight(){
  digitalWrite(checkLight, HIGH);
  delay(1000);
  digitalWrite(checkLight, LOW);
  delay(1000*3);  
}

void WiFiSet(){
  const char* ssid = "";
  const char* password = "";
  WiFi.mode(WIFI_SAT);
  WiFi.disconnect();

  WiFi.begin(ssid, password);
  Serial.println("开始连接WiFi");
  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(500);
  }

  Serial.println("\n连接成功!");

  Serial.print("当前IP地址:");
  Serial.println(WiFi.localIP());
}

//编写重连函数，用于确保网络断开后能恢复连接
void reconnect(){
  while(!mqttClient.connected()){
    Serial.print("正在尝试MQTT连接...");

    if(mqttClient.connect("ESP32Client")){
      Serial.println("连接成功！");
      //主题订阅...
    }else{
      Serial.print("连接失败，状态：");
      Serial.println(client.state());
      Serial.println("5秒后重试");
      delay(5000);
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(checkLight, OUTPUT);
  WiFiSet();

  char* mqttServer = "broker.hivemp.com";
  int mqttPort = 1883;

  const char* mqtt_client_name = "MyDevice";
  const char* mqtt_sub_topic = "/ys/testsub";
  const char* mqtt_pub_topic = "/ys/testpub";

  WiFiClient client;
  PubSubClient mqttClient(client);

  //mqtt初始链接
  mqttClient.setServer(mqttServer, mqttPort);
}

void loop() {
  // put your main code here, to run repeatedly:
  CheckLight();

  //如果连接断开，需要进行重连
  if(!mqttClient.connected){
    reconnect();
  }

  mqttClient.loop();

  float temperature = readTemperature();

  char msg[50];
  snprint(msg, 50, "{\"temp\":%.2f}", temperature);

  if(mqttClient.publish(mqtt_sub_topic, msg)){
    Serial.println("消息发送成功");
  }else{
    Serial.println("消息发送失败");
  }
  
  delay(10000);

}
