#include <WiFi.h>
#include <PubSubClient.h>

//状态检测灯声明
const int checkLight = 2;
const int reedPin = 4;

//网络参数声明
const char* ssid = "";
const char* password = "";


//MQTT参数声明
char* mqttServer = "broker.hivemq.com";
int mqttPort = 1883;
const char* mqtt_client_name = "MyDevice";
const char* mqtt_sub_topic = "/ys/testsub";
const char* mqtt_pub_topic = "/ys/reed/state";
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

//干簧管检测设定
long lastCheckTime = 0;
bool lastReedState = false;



//用于在WiFi连接时显示正在工作-------------------------------
void CheckLight(){
  digitalWrite(checkLight, HIGH);
  delay(100);
  digitalWrite(checkLight, LOW);
  delay(100);  
}
//---------------------------------------------------------

//WiFi连接函数----------------------------------------------
void WiFiSet(){
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  WiFi.begin(ssid, password);
  Serial.println("开始连接WiFi");
  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(500);
    CheckLight();
  }

  Serial.println("\n连接成功!");
  Serial.print("当前IP地址:");
  Serial.println(WiFi.localIP());
}
//-----------------------------------------------------------


//MQTT回调函数---------------------------------------------------------
void mqttCallback(char* topic, byte* payload, unsigned int length){
  Serial.print("收到信息[");
  Serial.print(topic);
  Serial.print("]: ");

  for(int i = 0; i < length; i ++){
    Serial.print((char)payload[i]);
  }
  
  Serial.println();
}
//----------------------------------------------------------------------



//MQTT重连函数，用于确保网络断开后能恢复连接--------------------------------
void reconnect(){
  while(!mqttClient.connected()){
    Serial.print("正在尝试MQTT连接...");

    if(mqttClient.connect("ESP32Client")){
      Serial.println("连接成功！");
      //主题订阅...
      if(mqttClient.subscribe(mqtt_sub_topic)){
        Serial.print("已订阅主题：");
        Serial.println(mqtt_sub_topic);
      }else{
        Serial.println("订阅失败");
      }
    }else{
      Serial.print("连接失败，状态：");
      Serial.println(mqttClient.state());
      Serial.println("5秒后重试");
      delay(5000);
    }
  }
}
//------------------------------------------------------------------------


//干簧管检测函数-----------------------------------------------------------
bool readReedState(){
  if(digitalRead(reedPin) == LOW){
    return true;
  }else{
    return false;
  }
}
//------------------------------------------------------------------------


void setup() {
  Serial.begin(115200);
  pinMode(checkLight, OUTPUT);
  pinMode(reedPin, INPUT_PULLUP);

//WiFi初始化连接
  WiFiSet();

//mqtt初始链接
  mqttClient.setServer(mqttServer, mqttPort);
  mqttClient.setCallback(mqttCallback);
}


void loop() {
  // put your main code here, to run repeatedly:

  //如果连接断开，需要进行重连
  if(!mqttClient.connected()){
    reconnect();
  }
  mqttClient.loop();

  //检测干簧管状态，如果状态改变，就发送信号
  if(millis() - lastCheckTime > 100){
    lastCheckTime = millis();
    bool currentState = readReedState();
    if(currentState != lastReedState){
      lastReedState = currentState;

      String stateMSG = currentState?"CLOSED":"OPEN";  //假为OPEN，真为CLOSED
      if(mqttClient.publish(mqtt_pub_topic,stateMSG.c_str())){
        Serial.print("干簧管状态");
        Serial.println(stateMSG);
        CheckLight();
      }else{
        Serial.println("消息发送失败!");
      }
    }
  }
   
  delay(100);
}