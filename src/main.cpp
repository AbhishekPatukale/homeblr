#include "awsconnection.h"
#define SWITCH_COUNT 8
int switchPins[SWITCH_COUNT] = {5,17,16,15,13,2,19,18};

volatile bool switchStates[SWITCH_COUNT] = {false};
bool exec = false;

void IRAM_ATTR handleSwitchInterrupt(int index) {
    switchStates[index] = !switchStates[index]; // Toggle the state
    Serial.print("Switch ");
    Serial.print(index + 1);
    Serial.print(" state changed to: ");
    Serial.println(switchStates[index]);

    exec = true;
}
volatile bool switchTriggered[SWITCH_COUNT] = {false};

void IRAM_ATTR handleSwitchInterrupt0() { switchTriggered[0] = true; }
void IRAM_ATTR handleSwitchInterrupt1() { switchTriggered[1] = true; }
void IRAM_ATTR handleSwitchInterrupt2() { switchTriggered[2] = true; }
void IRAM_ATTR handleSwitchInterrupt3() { switchTriggered[3] = true; }
void IRAM_ATTR handleSwitchInterrupt4() { switchTriggered[4] = true; }
void IRAM_ATTR handleSwitchInterrupt5() { switchTriggered[5] = true; }
void IRAM_ATTR handleSwitchInterrupt6() { switchTriggered[6] = true; }
void IRAM_ATTR handleSwitchInterrupt7() { switchTriggered[7] = true; }


void configureSwitches() {
    for (int i = 0; i < SWITCH_COUNT; i++) {
        pinMode(switchPins[i], INPUT_PULLUP);
    }
}
void blink_twice()
{
  for (int i =0; i<5; i++){
  digitalWrite(l1, HIGH);
  digitalWrite(l2, HIGH);
  digitalWrite(l3, HIGH);
  digitalWrite(l4, HIGH);
  digitalWrite(l5, HIGH);
  digitalWrite(l6, HIGH);
  delay(1000);
  digitalWrite(l1, LOW);
  digitalWrite(l2, LOW);
  digitalWrite(l3, LOW);
  digitalWrite(l4, LOW);
  digitalWrite(l5, LOW);
  digitalWrite(l6, LOW);
  delay(1000);
}
}

void setup()
{
  Serial.begin(115200);
//
Serial.println("Starting... Checking stored credentials...");

    preference.begin("wifi_config", false);
    String savedSSID = preference.getString("SSID");
    String savedPass = preference.getString("PASSWORD");

    // Check if credentials exist
    if (savedSSID.length() > 0 && savedPass.length() > 0)
    {
      Serial.println("Found stored WiFi credentials. Sending to slaves...");

      // Step 1: Initialize mesh and send credentials to slaves
      WiFi.mode(WIFI_STA);
     // WiFi.disconnect(); // Just to ensure a clean start
      if (esp_now_init() != ESP_OK)
      {
        Serial.println("ESP-NOW init failed");
        return;
      }
      esp_now_register_recv_cb(OnDataRecv);

      Wifi_connect(true); // Sends credentials + waits for ACK

      if (ackCount >= totalSlaves)
      {
        Serial.println("All slaves acknowledged. Connecting to WiFi...");
        WiFi.begin(savedSSID.c_str(), savedPass.c_str());

        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 20)
        {
          delay(500);
          Serial.print(".");
          attempts++;
        }

        if (WiFi.status() == WL_CONNECTED)
        {
          Serial.println("\nConnected to WiFi!");
        }
        else
        {
          Serial.println("\nFailed to connect. Clearing preferences...");
          preference.clear();
          ESP.restart(); // Restart to enter AP mode
        }
      }
      else
      {
        Serial.println("Timeout waiting for ACKs. Not connecting to WiFi.");
      }
  } else {
    // No stored credentials: Start AP and get new credentials
    Serial.println("No stored credentials. Starting Config Portal...");
    wifiPortal.begin();

    // Wait until credentials are saved via portal
    while (preference.getString("SSID").isEmpty() || preference.getString("PASSWORD").isEmpty()) {
      wifiPortal.handleClient();
      Serial.print("Waiting for credentials... ");
      Serial.print(preference.getString("SSID"));
      Serial.print(" | ");
      Serial.println(preference.getString("PASSWORD"));
      delay(100);
      WiFi.begin(preference.getString("SSID"), preference.getString("PASSWORD"));
      
    }

    // Credentials saved; send to slaves
    
    Wifi_connect(false); // false indicates new credentials
    // Connect to the new WiFi
    WiFi.begin(preference.getString("SSID"), preference.getString("PASSWORD"));
  }
  Serial.println("WELCOME   ");
  delay(5000); 
  Serial.println("Connecting to WiFi...");
  WiFi.begin(preference.getString("SSID"), preference.getString("PASSWORD"));

  // Wait until connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
   // pinMode(2, OUTPUT);    // Set D2 pin as output
       //     digitalWrite(2, HIGH); // Turn ON D2
          //  Serial.println("Pin D2 is now HIGH.");

  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
//
  pinMode(l1, OUTPUT);
  pinMode(l2, OUTPUT);
  pinMode(l3, OUTPUT);
  pinMode(l4, OUTPUT);
  pinMode(l5, OUTPUT);
  pinMode(l6, OUTPUT);

  blink_twice();
  
 
  configureSwitches();

  attachInterrupt(digitalPinToInterrupt(switchPins[0]), handleSwitchInterrupt0, CHANGE);
  attachInterrupt(digitalPinToInterrupt(switchPins[1]), handleSwitchInterrupt1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(switchPins[2]), handleSwitchInterrupt2, CHANGE);
  attachInterrupt(digitalPinToInterrupt(switchPins[3]), handleSwitchInterrupt3, CHANGE);
  attachInterrupt(digitalPinToInterrupt(switchPins[4]), handleSwitchInterrupt4, CHANGE);
  attachInterrupt(digitalPinToInterrupt(switchPins[5]), handleSwitchInterrupt5, CHANGE)  ;
  attachInterrupt(digitalPinToInterrupt(switchPins[6]), handleSwitchInterrupt6, CHANGE)   ;
  attachInterrupt(digitalPinToInterrupt(switchPins[7]), handleSwitchInterrupt7, CHANGE)          ;



  AWSconnect();


  
  // publishMessage();
}


int val=0;
int wificount = 0;
bool wifidisconnected = false;
bool wificonnected = true;
void loop()
{
   if (WiFi.status() == WL_CONNECTED) {
        digitalWrite(2, HIGH);  // Ensure D2 is ON if Wi-Fi is connected
    } else {
        digitalWrite(2, LOW);   // Ensure D2 is OFF if Wi-Fi is disconnected
    }

  for (int i = 0; i < SWITCH_COUNT; i++) {
        if (switchTriggered[i]) {
            switchTriggered[i] = false; // Clear the flag
            int state = !digitalRead(switchPins[i]);
            Serial.print("Switch ");
            Serial.print(i + 1);
            Serial.print(" triggered. State: ");
            Serial.println(state);

            // Map switch to corresponding light
            switch (i) {
                case 0: 
                  // HandleDevice(l1, state); 
                  publishMessage("l1", state);
                  break;
                case 1: 
                  // HandleDevice(l2, state);                  
                  publishMessage("l2", state);                  
                  break;
                case 2: 
                  // HandleDevice(l3, state);                 
                  publishMessage("l3", state);
                  break;
                case 3: 
                  // HandleDevice(l4, state);                 
                  publishMessage("l4", state);
                  break;
                case 4: 
                  // HandleDevice(l5, state);                 
                  publishMessage("l5", state);
                  break;
                case 5: 
                  // HandleDevice(l6, state);                 
                  publishMessage("l6", state);
                  break;
                case 6: 
                  // HandleDevice(l7, state);                 
                  publishMessage("l7", state);
                  break;
                case 7: 
                  // HandleDevice(l8, state);                
                  publishMessage("l8", state); 
                  break;
                default: break;
            }
        }
    }

    // delay(10); // Avoid busy-waiting
    delay(1000);
    
  
  if(WiFi.status() == WL_CONNECTED)
  {
    wificonnected = true;
    wifidisconnected = false;
    if(!mqtt_client.connected())
  {
    AWSconnect();
  }
  }
  if(WiFi.status() != WL_CONNECTED)
  {
    wifidisconnected = true;
    wificonnected = false;
    Serial.println("WiFi disconnected, ATTEMPTING RECONNCETION");
    WiFi.begin(preference.getString("SSID"), preference.getString("PASSWORD")); 
    wificount++;
    delay(1000);
  

  }
  
  if(wifidisconnected == true && wificount >= 300)
  {
    //wifiPortal.begin();
    //Wifi_connect();
   // Wifi_connect(true); // Sends credentials + waits for ACK
    //AWSconnect();
    wificount = 0;

  }
  mqtt_client.loop();
}
