#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoOTA.h>
#include <ESP32Servo.h>
#include <DHT.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* OTA_PASSWORD = "CHANGE_THIS_PASSWORD";
#define FAN_PIN 18
#define LIGHT_PIN 19
#define PIR_PIN 27
#define DHT_PIN 4
#define DHT_TYPE DHT11
WebServer server(80); Servo fanServo, lightServo; DHT dht(DHT_PIN,DHT_TYPE);
int fanAngle=0, lightAngle=0; float temperature=NAN,humidity=NAN; bool motion=false; unsigned long lastRead=0;

void dataRoute(){
 String j="{";
 j+="\"temperature\":"+String(isnan(temperature)?-999:temperature,1);
 j+=",\"humidity\":"+String(isnan(humidity)?-999:humidity,1);
 j+=",\"motion\":"+String(motion?"true":"false");
 j+=",\"micLevel\":\"not configured\"";
 j+=",\"cpuMHz\":"+String(ESP.getCpuFreqMHz());
 j+=",\"freeHeap\":"+String(ESP.getFreeHeap());
 j+=",\"rssi\":"+String(WiFi.RSSI());
 j+=",\"uptime\":\""+String(millis()/1000)+" s\"";
 j+=",\"ip\":\""+WiFi.localIP().toString()+"\"";
 j+=",\"fanAngle\":"+String(fanAngle)+",\"lightAngle\":"+String(lightAngle);
 j+=",\"lastCommand\":\"Online speech backend not configured\"}";
 server.sendHeader("Cache-Control","no-store"); server.send(200,"application/json",j);
}
void servoRoute(){
 if(!server.hasArg("id")||!server.hasArg("angle")){server.send(400,"text/plain","Missing id/angle");return;}
 int id=server.arg("id").toInt(),a=constrain(server.arg("angle").toInt(),0,180);
 if(id==1){fanAngle=a;fanServo.write(a);}else if(id==2){lightAngle=a;lightServo.write(a);}else{server.send(400,"text/plain","Use servo id 1 or 2");return;}
 server.send(200,"application/json","{\"ok\":true}");
}
void setup(){
 Serial.begin(115200);pinMode(PIR_PIN,INPUT);dht.begin();
 fanServo.setPeriodHertz(50);lightServo.setPeriodHertz(50);
 fanServo.attach(FAN_PIN,500,2400);lightServo.attach(LIGHT_PIN,500,2400);
 fanServo.write(0);lightServo.write(0);
 WiFi.mode(WIFI_STA);WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
 while(WiFi.status()!=WL_CONNECTED){delay(300);Serial.print('.');}
 Serial.println();Serial.print("RoboHome IP: ");Serial.println(WiFi.localIP());
 ArduinoOTA.setHostname("RoboHomeAI");ArduinoOTA.setPassword(OTA_PASSWORD);ArduinoOTA.begin();
 server.on("/api/data",HTTP_GET,dataRoute);server.on("/api/servo",HTTP_POST,servoRoute);server.on("/api/servo",HTTP_GET,servoRoute);
 server.begin();
}
void loop(){
 ArduinoOTA.handle();server.handleClient();
 if(millis()-lastRead>=2000){lastRead=millis();float t=dht.readTemperature(),h=dht.readHumidity();if(!isnan(t))temperature=t;if(!isnan(h))humidity=h;motion=digitalRead(PIR_PIN);}
}