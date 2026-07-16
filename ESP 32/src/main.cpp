#include <WiFi.h>
#include "ThingSpeak.h"

char ssid[] = "PROOFKII💕";                    //
char pass[] = "0986794583";                         
unsigned long myChannelNumber = 3427577;            //เลข ID
const char * myWriteAPIKey = "CJC0OHXY4P0GP29T";    //API KEY

int keyIndex = 0;

WiFiClient  client;

// 📌 เพิ่มตรงนี้: ประกาศชื่อฟังก์ชันให้ PlatformIO รู้จักก่อนเรียกใช้งาน
void wifi_reconnect();
void thingspeak_single_write(byte ch, int value);
void thingspeak_multi_write();

void setup() 
{
  Serial.begin(115200);  //Initialize serial
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  Serial.println("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
}

void loop() 
{
  // เรียกใช้ฟังก์ชันตรวจสอบ Wi-Fi ก่อนส่งข้อมูล (แนะนำให้ใส่เพิ่มเพื่อความเสถียร)
  wifi_reconnect(); 
  
  ThingSpeak.setField(1, random(100));
  ThingSpeak.setField(2, random(200));
  thingspeak_multi_write();
  delay(20000);
}

void wifi_reconnect() 
{
  if (WiFi.status() != WL_CONNECTED) 
  {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(ssid);
    while (WiFi.status() != WL_CONNECTED) 
    {
      WiFi.begin(ssid, pass);
      Serial.print(".");
      delay(5000);
    }
    Serial.println("\nConnected.");
  }
}

void thingspeak_single_write(byte ch, int value) 
{
  int x = ThingSpeak.writeField(myChannelNumber, ch, value, myWriteAPIKey);
  if (x == 200) 
  { 
    Serial.println("Channel " + String(ch) + " update value " + String(value) + " successful.");
  }
  else 
  {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
}

void thingspeak_multi_write() 
{
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) 
  {
    Serial.println("Multichannel update successful.");
  }
  else 
  {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
}