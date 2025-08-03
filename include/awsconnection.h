
#ifndef AWSCONNECTION_h
#define AWSCONNECTION_h

#include <Arduino.h>
#include <WiFi.h>
#include "credentials.h"
#include <ArduinoJson.h>
#include <MQTTClient.h>
#include <WiFiClientSecure.h>
#include <cmath>
#include <esp_now.h>
#include <Preferences.h>
#include "dimmable_light.h"
#include "WiFiConfig.h"
#include <unity.h>

// Replace with your actual slave MAC addresses
uint8_t slaveMACs[][6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff} ; // Slave 1

int totalSlaves = 1;
int ackCount = 0;

typedef struct struct_message {
  char ssid[32];
  char wifi_password[32];
} struct_message;
struct_message credsToSend;


Preferences preference;
WiFiConfigPortal wifiPortal;

bool wifiManRestart= false;

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  if (len >= 3 && strncmp((char*)incomingData, "ACK", 3) == 0) {
    ackCount++;
    Serial.printf("Received ACK from %02X:%02X:%02X:%02X:%02X:%02X\n",
      mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  }
}

#define PUB_TOPIC "$aws/things/Bennalkar_SmartHome/shadow/name/secondfloor/update"
#define DELTA_TOPIC "$aws/things/Bennalkar_SmartHome/shadow/name/secondfloor/update/delta"
#define ROOMNAME "ROOM"
// config


// #define sub_topic "$aws/things/SHDemo/shadow/update/delta"
// #define pub_topic "$aws/things/SHDemo/shadow/update"

#define l1 14
#define l2 27
#define l3 26
#define l4 25
#define l5 33
#define l6 32

// DimmableLight l1(14); //W
// DimmableLight l2(27); //W
// DimmableLight l3(26); //W   //NOT WORKING-14,16
// DimmableLight l4(25); //W

// DimmableLight l5(33); //W
// DimmableLight l6(32); //W
// DimmableLight l7(22); //W
// DimmableLight l8(23); //W
const int syncPin = 4;

void reportMessage(const char *reportedPayload);
// void IRAM_ATTR handle_software_interrupt(){
WiFiClientSecure wifi_client = WiFiClientSecure();
MQTTClient mqtt_client = MQTTClient(2048);


void HandleDevice(int_least16_t &light, int state)//, int strength)
{
    
    
  if (state == 1)
  {
    // light.setBrightness(255);
    digitalWrite(light, HIGH);
    Serial.print("SETTING Light STATE : " );
    Serial.println("l :"+String(state));   
    
  }
  else if(state ==0)
  {
    // light.setBrightness(0);
      digitalWrite(light, LOW);
    Serial.print("SETTING Light STATE : " );
    Serial.println("l :"+String(state));
  }
//   if(strength >= 0)
//   {
    
//     strength = map(strength,1,5,95,255);
//     light.setBrightness(strength);
    
//     Serial.println("SETTING Light STRENGTH : " +String(strength));
//   }
//   else if(state == 0)
//   {
//     light.setBrightness(state);
//     Serial.println("SETTING Light STATE : " +String(state));
//   }
}

void IncomingMessageHandler(String &topic, String &payload) {
    Serial.print(F("incoming: "));
    Serial.println(topic);
    Serial.println(payload);

    StaticJsonDocument<2048> doc1;
    DeserializationError error = deserializeJson(doc1, payload);
    if (error) {
        Serial.println("ERROR DESERIALIZING:");
        return;
    }

    for (JsonPair kv : doc1["state"].as<JsonObject>()) {
        String room = kv.key().c_str();
        JsonObject roomState = kv.value().as<JsonObject>();

        Serial.println("Room: " + String(room));

        if (room == ROOMNAME) {
            for (JsonPair device : roomState) {
                
                String deviceName = device.key().c_str();
                int deviceState = device.value().as<int>();

                if (deviceName.startsWith("l")) {
                    int lightNumber = deviceName.substring(1).toInt();
                    // int state = deviceState.toInt();
                    
                    // int state = deviceState["state"].isNull() ? -1 : deviceState["state"].as<int>();
                    // int strength = deviceState["strength"].isNull() ? -1 : deviceState["strength"].as<int>();

                    // Serial.println("LIGHT NO: " + String(lightNumber) + "  DEVICE STATE : " + String(state) + "  STRENGTH : " + String(strength));

                    switch (lightNumber) {
                        case 1:
                            // if (state != -1 || strength != -1) {
                                // myData.light1_state = state;
                                // myData.light1_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l1, deviceState);//, state, strength);
                                digitalWrite(l1, deviceState);
                            // }
                            break;
                        case 2:
                            // if (state != -1 || strength != -1) {
                                // myData.light2_state = state;
                                // myData.light2_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l2,deviceState);//, state, strength);
                                digitalWrite(l2, deviceState);
                            // }
                            break;
                        case 3:
                            // if (state != -1 || strength != -1) {
                                // myData.light3_state = state;
                                // myData.light3_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l3,deviceState);//, state, strength);
                                digitalWrite(l3, deviceState);
                            // }
                            break;
                        case 4:
                            // if (state != -1 || strength != -1) {
                                // myData.light4_state = state;
                                // myData.light4_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l4,deviceState);//, state, strength);
                                digitalWrite(l4, deviceState);
                            // }
                            break;
                        case 5:
                            // if (state != -1 || strength != -1) {
                                // myData.light5_state = state;
                                // myData.light5_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l5,deviceState);//, state, strength);
                                digitalWrite(l5, deviceState);
                            // }
                            break;
                        case 6:
                            // if (state != -1 || strength != -1) {
                                // myData.light6_state = state;
                                // myData.light6_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l6,deviceState);//, state, strength);
                                digitalWrite(l6, deviceState);
                            // }
                            break;
                        case 7:
                            // if (state != -1 || strength != -1) {
                                // myData.light7_state = state;
                                // myData.light7_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l7,deviceState);//, state, strength);
                            // }
                            break;
                        case 8:
                            // if (state != -1 || strength != -1) {
                                // myData.light8_state = state;
                                // myData.light8_strength = map(strength, 1, 5, 1, 255);
                                // HandleDevice(l8,deviceState);//, state, strength);
                            // }
                            break;
                        default:
                            break;
                    }
                }
            }
        }
    }

    doc1.clear();
    reportMessage(payload.c_str());
}

bool sentdata=false;


int count;
/*void Wifi_connect()
{
  preference.begin("wifi_creds",false);

  bool isCredStored = preference.getBool("isCredStored");
  // while (isCredStored == true && sentdata==false)
  // {
  //   // ESP-NOW WORK
    
  //     WiFi.mode(WIFI_STA);
  //     Serial.println("====================CHECKING STORED SETTINGS=========================");
  //     delay(2000);
  //     Serial.println(preference.getString("SSID"));
  //     Serial.println(preference.getString("PASSWORD"));
  //     // Serial.println("WIFI CHANNEL == " +String(WiFi.channel()));
      

      

  // }  
//=================================================================================================================================================================================
  delay(500);
  if(isCredStored == false){
  Serial.println("Connecting to WIFI");
  

  // while (WiFi.status() != WL_CONNECTED)
  // {
  //   Serial.print(".");
  //   delay(50);
  // }

  // WiFi.mode(WIFI_STA);
  if(WiFi.status() == WL_CONNECTED && isCredStored == false)
  {
    Serial.println(F("WiFi Connected"));
    Serial.println(WiFi.SSID());
    Serial.println(WiFi.psk());
    preference.putString("SSID", WiFi.SSID());
    preference.putString("PASSWORD", WiFi.psk());
    preference.putBool("isCredStored", true);
    Serial.println("\n\n RESTARTING !!!!\n\n");
    // ESP.restart();
  }
  }
    

  delay(2000);
  

        // Initialize slave status
        // for (int i = 0; i < slaveCount; i++) {
        //     memcpy(slaves[i].mac, slaveMACs[i], 6);
        //     slaves[i].ackReceived = false;
        //     delay(100);
        // }

        // sendCredentialsToAllSlaves();
    //  else {
    //     Serial.println("ESP-NOW initialization failed.");
    // }
  DimmableLight::setSyncPin(syncPin );
  DimmableLight::begin();
  // Serial.println(F(WiFi.localIP()));
  

   
}*/
void Wifi_connect(bool credentialsExist) {

    WiFi.mode(WIFI_STA);
WiFi.disconnect();

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);

  // Add peers
  for (int i = 0; i < totalSlaves; i++) {
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, slaveMACs[i], 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (!esp_now_is_peer_exist(slaveMACs[i])) {
      if (esp_now_add_peer(&peerInfo) != ESP_OK) {
        Serial.println("Failed to add peer");
      }
    }
  }

  String ssid = preference.getString("SSID");
  String pass = preference.getString("PASSWORD");
  strncpy(credsToSend.ssid, ssid.c_str(), sizeof(credsToSend.ssid));
  strncpy(credsToSend.wifi_password, pass.c_str(), sizeof(credsToSend.wifi_password));

  Serial.println("Broadcasting credentials via ESP-NOW...");
  for (int i = 0; i < totalSlaves; i++) {
    esp_err_t result = esp_now_send(slaveMACs[i], (uint8_t *) &credsToSend, sizeof(credsToSend));
    Serial.printf("Sending to Slave %d: %s\n", i+1, result == ESP_OK ? "Success" : "Fail");
    delay(1000); // small delay between sends
  }

  // Wait for ACKs
  unsigned long start = millis();
  while (ackCount < totalSlaves && millis() - start < 60000) {
    delay(500);
  }

  if (ackCount >= totalSlaves) {
    Serial.println("All slaves ACKed!");
  } else {
    Serial.println("Timeout: Not all slaves ACKed.");
  }

  esp_now_deinit();  // Clean up
}


void AWSconnect()
{

  wifi_client.setCACert(ROOT_CA);
  wifi_client.setCertificate(CERTFICATE_KEY);
  wifi_client.setPrivateKey(PRIVATE_KEY);
  mqtt_client.begin(endpoint, 8883, wifi_client);
  mqtt_client.onMessage(IncomingMessageHandler);
  Serial.println(F("connecting to AWS"));
  mqtt_client.connect(THINGNAME);
  
  if(!mqtt_client.connect(THINGNAME));
  {
    Serial.print("*");
    delay(50);
  }
  Serial.print("connected To AWS");

//   if (!mqtt_client.connected())
//   {
//     Serial.println(F("Connection Timeout"));
//   }
  mqtt_client.subscribe(DELTA_TOPIC);
}

void publishMessage(String light, int state)
{
  /*
   * we have created Json object and stores the data recived from slave board
   * {"state" : {"reported":{"room1:{"light1: "ON","light2":"OFF"}","rooom2":{"light21":"OFF","light22":"OFF"}}}}   // json format
   * and then we have serialize the json object before sending it to aws
   */
  StaticJsonDocument<2048> doc;
  JsonObject stateobj = doc.createNestedObject("state");
  JsonObject desiredobj = stateobj.createNestedObject("desired");
  JsonObject roomobj = desiredobj.createNestedObject(ROOMNAME);
  
  roomobj[light] = state;
  
    Serial.println("\n\n===========");
  char jsonBuffer[512];
  serializeJson(doc, jsonBuffer);             // serializing doc json object into jsonbuffer
  mqtt_client.publish(PUB_TOPIC, jsonBuffer); // updating device shadow (Default topic defined above )
  Serial.println(F(jsonBuffer));
//   mqtt_client.publish(PUB_TOPIC, jsonBuffer); // updating defined topic
  Serial.println(F("Sent a message"));
  doc.clear();
  Serial.println("==========\n\n");
}

void reportMessage(const char *reportedPayload)
{
  /**

   * we have created Json object and stores the data recived from slave board
   * {"state" : {"reported":{"room1:{"light1: "ON","light2":"OFF"}","rooom2":{"light21":"OFF","light22":"OFF"}}}}   // json format
   * and then we have serialize the json object before sending it to aws
   */
  StaticJsonDocument<2048> incomingDoc;
  DeserializationError err = deserializeJson(incomingDoc, reportedPayload);
  if (err)
  {
    Serial.print(F("\nDeserialize failed in reported !!:  "));
    Serial.println(F(err.c_str()));
    return;
  }
  DynamicJsonDocument reportedDoc(2048);

  JsonObject state = reportedDoc.createNestedObject("state");
  // JsonObject reported = state.createNestedObject("reported");
  state["reported"] = incomingDoc["state"];

  char shadowPayload[512];
  serializeJson(reportedDoc, shadowPayload);
  // Serial.println(shadowPayload);
  mqtt_client.publish(PUB_TOPIC, shadowPayload);

  incomingDoc.clear();
  reportedDoc.clear();
  Serial.println(F("\n\nREPORtED SENT\n\n"));
}

#endif