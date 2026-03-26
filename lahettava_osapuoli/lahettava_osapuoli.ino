//Lähettävä osapuoli
//Paulin muutokset
// versio 007
/*********
  Rui Santos
  Complete project details at
  https://RandomNerdTutorials.com/esp-now-one-to-many-esp32-esp8266/
  
*********/

#include <esp_now.h>
#include <WiFi.h>

// REPLACE WITH YOUR ESP RECEIVER'S MAC ADDRESS
uint8_t broadcastAddress1[] = {0x7C, 0x87, 0xCE, 0x2D, 0x75, 0x24};
//uint8_t broadcastAddress1[] = {0xB0, 0xB2, 0x1C, 0x97, 0x3C, 0x20};
//uint8_t broadcastAddress2[] = {0xFF, , , , , };
//uint8_t broadcastAddress3[] = {0xFF, , , , , };
//7C:87:CE:2D:75:24

#define BUTTON_PIN_ETE 25  // Eteenpäin
#define BUTTON_PIN_SEIS 26 //Seis
#define BUTTON_PIN_TAA 27 //Taaksepäin

// Painonappi muuttujat:
// Eteenpäin
int lastState_1 = LOW;  // the previous state from the input pin
int currentState_1;     // the current reading from the input pin
bool btnStatusReleased_1 = false;
bool btnStatusPressed_1 = false;
unsigned long btnPressedTime_1 = 0;
unsigned long shortPressPeriod_1;
bool timeriStarted_1 = false;
bool timeriReStarted_1 = false;
int kierros_1 = 0;
bool kerranPainettu_1 = false;
bool pohjassaVielakin_1 = false;

// Seis
int lastState_2 = LOW;  // the previous state from the input pin
int currentState_2;     // the current reading from the input pin
bool btnStatusReleased_2 = false;
bool btnStatusPressed_2 = false;
unsigned long btnPressedTime_2 = 0;
unsigned long shortPressPeriod_2;
bool timeriStarted_2 = false;
bool timeriReStarted_2 = false;
int kierros_2 = 0;
bool kerranPainettu_2 = false;
bool pohjassaVielakin_2 = false;

// Taaksepäin
int lastState_3 = LOW;  // the previous state from the input pin
int currentState_3;     // the current reading from the input pin
bool btnStatusReleased_3 = false;
bool btnStatusPressed_3 = false;
unsigned long btnPressedTime_3 = 0;
unsigned long shortPressPeriod_3;
bool timeriStarted_3 = false;
bool timeriReStarted_3 = false;
int kierros_3 = 0;
bool kerranPainettu_3 = false;
bool pohjassaVielakin_3 = false;

int erotusAika = 400;

// Aseta lähetystila  muuttujat
int ButtonValue = 0;
int ValueToSent = 0;

// muut tila muuttujat
bool pitkaPainallusPainettu_1 = false;
bool pitkaPainallusVapautett_1 = false;
bool pitkaPainallusPainettu_3 = false;
bool pitkaPainallusVapautett_3 = false;


typedef struct koonti_paketti {
  int eteenpainKerta;
  int eteenpainJatkuvaPainettu;
  int eteenpainJatkuvaVapautettu;
  int seis;
  int taaksepainKerta;
  int taaksepainJatkuvaPainettu;
  int taaksepainJatkuvaVapautettu;
} koonti_paketti;

koonti_paketti buttonPacket;

esp_now_peer_info_t peerInfo;

// callback when data is sent


void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  char macStr[18];
  snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
           mac_addr[0], mac_addr[1], mac_addr[2],
           mac_addr[3], mac_addr[4], mac_addr[5]);

  Serial.print("Lähetysosoite: ");
  Serial.print(macStr);
  Serial.print(" – Tila: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "EPÄONNISTUI");

//void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  //char macStr[18];
  //Serial.print("Packet to: ");
  //Copies the sender mac address to a string
  
  //snprintf(macStr, sizeof(macStr), "%02x:%02x:%02x:%02x:%02x:%02x",
  //         mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
  //Serial.println(macStr);
 /* 
  Serial.print(" send status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
  Serial.print("eteenpainKerta: ");
  Serial.println(buttonPacket.eteenpainKerta);
  Serial.print("eteenpainJatkuvaPainettu: ");
  Serial.println(buttonPacket.eteenpainJatkuvaPainettu);
  Serial.print("eteenpainJatkuvaVapautettu: ");
  Serial.println(buttonPacket.eteenpainJatkuvaVapautettu);
  Serial.print("Seis : ");
  Serial.println(buttonPacket.seis);
  Serial.print("taaksepainKerta: ");
  Serial.println(buttonPacket.taaksepainKerta);
  Serial.print("taaksepainJatkuvaPainettu: ");
  Serial.println(buttonPacket.taaksepainJatkuvaPainettu);
  Serial.print("taaksepainJatkuvaVapautettu: ");
  Serial.println(buttonPacket.taaksepainJatkuvaVapautettu);
*/
  //Serial.print("taaksepainKerta: ");
  //Serial.println(buttonPacket.taaksepainKerta);

}
 
void setup() {
  Serial.begin(115200);
  
  pinMode(BUTTON_PIN_ETE, INPUT_PULLUP);
  pinMode(BUTTON_PIN_SEIS, INPUT_PULLUP);
  pinMode(BUTTON_PIN_TAA, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);
 
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  esp_now_register_send_cb(OnDataSent);
   
  // register peer
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  // register first peer  
  memcpy(peerInfo.peer_addr, broadcastAddress1, 6);
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}


void loop() {

// painonappi ETEENPÄIN 
  currentState_1 = digitalRead(BUTTON_PIN_ETE);

  if (lastState_1 == HIGH && currentState_1 == LOW) {
    Serial.println("The button 1 is pressed");
    btnStatusPressed_1 = true;
    btnStatusReleased_1 = false;
  }
  else if (lastState_1 == LOW && currentState_1 == HIGH) {
    Serial.println("The button 1 is released");
    btnStatusReleased_1 = true;
    btnStatusPressed_1 = false;
  }

  if (btnStatusPressed_1 == true ) {
    if (kierros_1 == 0){
    btnPressedTime_1 = millis();
    shortPressPeriod_1 = btnPressedTime_1 + erotusAika;
    timeriStarted_1 = true;
    kierros_1 = 1;
    //Serial.println ("luuppi 1 ");
    }
  }

  if (timeriStarted_1 == true && shortPressPeriod_1 > millis()) {
    //Serial.println ("Alle ajan");
    if (btnStatusReleased_1 == true) {
      Serial.println ("Kerran painettu 1");
      timeriStarted_1 = false;
      kierros_1 = 0;
      kerranPainettu_1 = true;
    }
  }
// Lähetä Kerran painettu eteenpäin
  if (kerranPainettu_1 == true && btnStatusReleased_1 == true) {
    Serial.println ("Kerta painallus Eteenpäin 1");

    buttonPacket.eteenpainKerta = 1;
    buttonPacket.eteenpainJatkuvaPainettu = 0;
    buttonPacket.eteenpainJatkuvaVapautettu = 0;
    buttonPacket.seis = 0;
    buttonPacket.taaksepainKerta = 0;
    buttonPacket.taaksepainJatkuvaPainettu = 0;
    buttonPacket.taaksepainJatkuvaVapautettu = 0;

    esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &buttonPacket, sizeof(koonti_paketti));
    kerranPainettu_1 = false;

    if (result == ESP_OK) {
       Serial.println("Sent with success");
    }
    else {
    Serial.println("Error sending the data");
    }
  }
// Lähetä Pohjassa vieläkin eteenpäin
  if (timeriStarted_1 == true && shortPressPeriod_1 < millis() && btnStatusPressed_1 == true && pitkaPainallusPainettu_1 == false) {
    Serial.println ("Pitkä painallus painettu 1");

    buttonPacket.eteenpainKerta = 0;
    buttonPacket.eteenpainJatkuvaPainettu = 1;
    buttonPacket.eteenpainJatkuvaVapautettu = 0;
    buttonPacket.seis = 0;
    buttonPacket.taaksepainKerta = 0;
    buttonPacket.taaksepainJatkuvaPainettu = 0;
    buttonPacket.taaksepainJatkuvaVapautettu = 0;

    pitkaPainallusPainettu_1 = true;

    esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &buttonPacket, sizeof(koonti_paketti));
    pohjassaVielakin_1 = true;

    if (result == ESP_OK) {
       Serial.println("Sent with success");
    }
    else {
    Serial.println("Error sending the data");
    }
  }

  if (pohjassaVielakin_1 == true && btnStatusReleased_1 == true && pitkaPainallusPainettu_1 == true) {
    timeriStarted_1 = false;
    kierros_1 = 0;
    pohjassaVielakin_1 = false;
    Serial.println ("Pitkä painallus vapautettu 1");

    buttonPacket.eteenpainKerta = 0;
    buttonPacket.eteenpainJatkuvaPainettu = 0;
    buttonPacket.eteenpainJatkuvaVapautettu = 1;
    buttonPacket.seis = 0;
    buttonPacket.taaksepainKerta = 0;
    buttonPacket.taaksepainJatkuvaPainettu = 0;
    buttonPacket.taaksepainJatkuvaVapautettu = 0;

    pitkaPainallusPainettu_1  = false;

    esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &buttonPacket, sizeof(koonti_paketti));
    pohjassaVielakin_1 = false;

    if (result == ESP_OK) {
       Serial.println("Sent with success");
    }
    else {
    Serial.println("Error sending the data");
    }
  }

  // save the the last state
  lastState_1 = currentState_1;


  //Seuraaava napppi: SEIS
  currentState_2 = digitalRead(BUTTON_PIN_SEIS);

  if (lastState_2 == HIGH && currentState_2 == LOW) {
    Serial.println("The button is pressed 2");
    btnStatusPressed_2 = true;
    btnStatusReleased_2 = false;
  }
  else if (lastState_2 == LOW && currentState_2 == HIGH) {
    Serial.println("The button is released 2");
    btnStatusReleased_2 = true;
    btnStatusPressed_2 = false;
  }

  if (btnStatusPressed_2 == true ) {
    if (kierros_2 == 0){
    btnPressedTime_2 = millis();
    shortPressPeriod_2 = btnPressedTime_2 + erotusAika;
    timeriStarted_2 = true;
    kierros_2 = 1;
    //Serial.println ("luuppi 2 ");
    }
  }

  if (timeriStarted_2 == true && shortPressPeriod_2 > millis()) {
    //Serial.println ("Alle ajan");
    if (btnStatusReleased_2 == true) {
      Serial.println ("Kerran painettu 2");
      timeriStarted_2 = false;
      kierros_2 = 0;
      kerranPainettu_2 = true;
    }
  }
// Lähetä Seis
  if (kerranPainettu_2 == true && btnStatusReleased_2 == true) {
    Serial.println ("Kerta painallus Seis 2");
    //buttonPacket.seis = kerranPainettu_2;
    buttonPacket.eteenpainKerta = 0;
    buttonPacket.eteenpainJatkuvaPainettu = 0;
    buttonPacket.eteenpainJatkuvaVapautettu = 0;
    buttonPacket.seis = 1;
    buttonPacket.taaksepainKerta = 0;
    buttonPacket.taaksepainJatkuvaPainettu = 0;
    buttonPacket.taaksepainJatkuvaVapautettu = 0;

    esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &buttonPacket, sizeof(koonti_paketti));
    kerranPainettu_2 = false;
  
    if (result == ESP_OK) {
       Serial.println("Sent with success");
    }
    else {
    Serial.println("Error sending the data");
    }
  }
  
/*
  if (timeriStarted_2 == true && shortPressPeriod_2 < millis() && btnStatusPressed_2 == true) {
    Serial.println ("Pohjassa vieläkin Seis");
    pohjassaVielakin_2 = true;
  }

  if (pohjassaVielakin_2 = true && btnStatusReleased_2 == true) {
    timeriStarted_2 = false;
    kierros_2 = 0;
    pohjassaVielakin_2 = false;
  }
  */

  // save the the last state
  lastState_2 = currentState_2;


  //Seuraaava: napppi TAAKSE
  currentState_3 = digitalRead(BUTTON_PIN_TAA);

  if (lastState_3 == HIGH && currentState_3 == LOW) {
    Serial.println("The button is pressed 3");
    btnStatusPressed_3 = true;
    btnStatusReleased_3 = false;
  }
  else if (lastState_3 == LOW && currentState_3 == HIGH) {
    Serial.println("The button is released 3");
    btnStatusReleased_3 = true;
    btnStatusPressed_3 = false;
  }

  if (btnStatusPressed_3 == true ) {
    if (kierros_3 == 0){
    btnPressedTime_3 = millis();
    shortPressPeriod_3 = btnPressedTime_3 + erotusAika;
    timeriStarted_3 = true;
    kierros_3 = 1;
    //Serial.println ("luuppi 3 ");
    }
  }

  if (timeriStarted_3 == true && shortPressPeriod_3 > millis()) {
    //Serial.println ("Alle ajan");
    if (btnStatusReleased_3 == true) {
      Serial.println ("Kerran painettu 3");
      timeriStarted_3 = false;
      kierros_3 = 0;
      kerranPainettu_3 = true;
    }
  }
// Lähetä kerran painettu taaksepäin
  if (kerranPainettu_3 == true && btnStatusReleased_3 == true) {
    Serial.println ("Kerta painallus Taaksepäin 3");

    buttonPacket.eteenpainKerta = 0;
    buttonPacket.eteenpainJatkuvaPainettu = 0;
    buttonPacket.eteenpainJatkuvaVapautettu = 0;
    buttonPacket.seis = 0;
    buttonPacket.taaksepainKerta = 1;
    buttonPacket.taaksepainJatkuvaPainettu = 0;
    buttonPacket.taaksepainJatkuvaVapautettu = 0;
    
    esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &buttonPacket, sizeof(koonti_paketti));
    kerranPainettu_3 = false;

    if (result == ESP_OK) {
       Serial.println("Sent with success");
    }
    else {
    Serial.println("Error sending the data");
    
    }
  }
  
// Lähetä Pohjassa vieläkin taaksepäin
  if (timeriStarted_3 == true && shortPressPeriod_3 < millis() && btnStatusPressed_3 == true && pitkaPainallusPainettu_3 == false) {
    Serial.println ("Pitkä painallus Taaksepäin Painettu 3");

    buttonPacket.eteenpainKerta = 0;
    buttonPacket.eteenpainJatkuvaPainettu = 0;
    buttonPacket.eteenpainJatkuvaVapautettu = 0;
    buttonPacket.seis = 0;
    buttonPacket.taaksepainKerta = 0;
    buttonPacket.taaksepainJatkuvaPainettu = 1;
    buttonPacket.taaksepainJatkuvaVapautettu = 0;

    esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &buttonPacket, sizeof(koonti_paketti));
    pohjassaVielakin_3 = true;
    pitkaPainallusPainettu_3 = true;
  
    if (result == ESP_OK) {
       Serial.println("Sent with success");
    }
    else {
    Serial.println("Error sending the data");
    }
  }

  if (pohjassaVielakin_3 == true && btnStatusReleased_3 == true && pitkaPainallusPainettu_3 == true) {
    timeriStarted_3 = false;
    kierros_3 = 0;
    pohjassaVielakin_3 = false;
    Serial.println ("Pitkä painallus Taaksepäin vapautettu 3");

    buttonPacket.eteenpainKerta = 0;
    buttonPacket.eteenpainJatkuvaPainettu = 0;
    buttonPacket.eteenpainJatkuvaVapautettu = 0;
    buttonPacket.seis = 0;
    buttonPacket.taaksepainKerta = 0;
    buttonPacket.taaksepainJatkuvaPainettu = 0;
    buttonPacket.taaksepainJatkuvaVapautettu = 1;

    pitkaPainallusPainettu_3 = false;

    esp_err_t result = esp_now_send(broadcastAddress1, (uint8_t *) &buttonPacket, sizeof(koonti_paketti));
    pohjassaVielakin_3 = false;

    if (result == ESP_OK) {
       Serial.println("Sent with success");
    }
    else {
    Serial.println("Error sending the data");
    }
  }

  // save the the last state
  lastState_3 = currentState_3;

  //delay(2000);
}