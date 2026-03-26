/*********
//Pauli muuotokset
//vastaaanota
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com/esp-now-one-to-many-esp32-esp8266/
  
  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.
  
  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.
*********/

#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_MCP4725.h>

Adafruit_MCP4725 dac;
// Set this value to 9, 8, 7, 6 or 5 to adjust the resolution
#define DAC_RESOLUTION    (8)
// minmi on 0 ja maksimi 4096
// I2C pinnit SDA = 21 ja SCL 22
//https://randomnerdtutorials.com/esp32-i2c-communication-arduino-ide/

//määritä moottorin ohjausmuuttujat
int eteenpainPerus = 1884; //2,3 V
int eteenpainMuuttuva = eteenpainPerus;
int taaksepainPerus = 1802; //2,2 V
int taaksepainMuuttuva = taaksepainPerus;
int pysaytaKone = 1843; //maksimin ja minimin keskiarvo 2,25 V
int eteenpainUusi = 0;
int taaksepainUusi = 0;
int dacOhjausarvo = 0;
int muutosKerta = 75;
int taysillaEteenpain = 3277; //4 volttia
int taysillaTaaksepain = 410; //0.5 volttia



//tilat
bool suuntaEteenpain = false;
bool suuntaTaaksepain = false;


//Structure to receive data
//Must match the sender structure
typedef struct koonti_paketti {
  int eteenpainKerta;
  int eteenpainJatkuvaPainettu;
  int eteenpainJatkuvaVapautettu;
  int seis;
  int taaksepainKerta;
  int taaksepainJatkuvaPainettu;
  int taaksepainJatkuvaVapautettu;

} koonti_paketti;

//Create a struct_message called myData
//test_struct myData;
koonti_paketti myData;

//callback function that will be executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);
  /*Serial.print("eteenpainKerta: ");
  Serial.println(myData.eteenpainKerta);
  Serial.print("eteenpainJatkuvaPainettu: ");
  Serial.println(myData.eteenpainJatkuvaPainettu);
  Serial.print("eteenpainJatkuvaVapautettu: ");
  Serial.println(myData.eteenpainJatkuvaVapautettu);
  Serial.print("Seis : ");
  Serial.println(myData.seis);
  Serial.print("taaksepainKerta: ");
  Serial.println(myData.taaksepainKerta);
  Serial.print("taaksepainJatkuvaPainettu: ");
  Serial.println(myData.taaksepainJatkuvaPainettu);
  Serial.print("taaksepainJatkuvaVapautettu: ");
  Serial.println(myData.taaksepainJatkuvaVapautettu);
  */
  Serial.print("taaksepainKerta: ");
  Serial.println(myData.taaksepainKerta);

}
 
void setup() {
  //Initialize Serial Monitor
  Serial.begin(115200);

  dac.begin(0x62);
  
  //Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  //Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
     Serial.println("Error initializing ESP-NOW");
     Serial.println("Ei yhteyttä");
    return;
  }
  
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {
	//Jos ei yhteyttä, sammuta moottori
  /* if (esp_now_init() != ESP_OK) {
         dac.setVoltage(pysaytaKone,false);
  }
*/

//Hiljennä vauhtia taaksepäin
  if (myData.eteenpainKerta == 1 && suuntaTaaksepain == true) {
     taaksepainUusi = taaksepainMuuttuva + muutosKerta;
     if (taaksepainUusi > 400 && taaksepainUusi < 1840) {
     dacOhjausarvo = taaksepainUusi;
     dac.setVoltage(dacOhjausarvo, false);
     Serial.println(taaksepainUusi);
     Serial.println("Hidasta taaksepäin kerta");
     taaksepainMuuttuva = taaksepainUusi;
     suuntaTaaksepain = true;
     suuntaEteenpain = false;
     Serial.println(dacOhjausarvo);
     }
     myData.eteenpainKerta = 0;
  }

//Eteenpäin kerran
  if (myData.eteenpainKerta == 1) {
	   eteenpainUusi = eteenpainMuuttuva  + muutosKerta;
     if (eteenpainUusi > 1840 && eteenpainUusi < 3264) {
     dacOhjausarvo = eteenpainUusi;
	   dac.setVoltage(dacOhjausarvo, false);
     Serial.println(eteenpainUusi);
	   taaksepainMuuttuva = taaksepainPerus;
	   //pysaytaKone = 1840;
     Serial.println("Eteenpäin kerta");
     eteenpainMuuttuva  = eteenpainUusi;
     suuntaEteenpain = true;
     suuntaTaaksepain = false;
     myData.eteenpainKerta = 0;
     Serial.println(dacOhjausarvo);
     }
	}

  if (myData.eteenpainJatkuvaPainettu == 1) {
	   eteenpainUusi = taysillaEteenpain;
     dacOhjausarvo = eteenpainUusi;
	   dac.setVoltage(dacOhjausarvo, false);
	   Serial.println(eteenpainUusi);
     taaksepainMuuttuva = taaksepainPerus;
	   //pysaytaKone = 1840;
     Serial.println("Eteenpäin täysillä");
     suuntaEteenpain = true;
     suuntaTaaksepain = false;
     myData.eteenpainJatkuvaPainettu = 0;
     Serial.println(dacOhjausarvo);
	}

  if (myData.eteenpainJatkuvaVapautettu == 1) {
	   eteenpainUusi = pysaytaKone;
     dacOhjausarvo = eteenpainUusi;
	   dac.setVoltage(dacOhjausarvo, false);
	   Serial.println(eteenpainUusi);
     eteenpainMuuttuva  = eteenpainPerus;
     taaksepainMuuttuva = taaksepainPerus;
	   //pysaytaKone = 1840;
     Serial.println("Seis");
     suuntaEteenpain = false;
     suuntaTaaksepain = false;
     myData.eteenpainJatkuvaVapautettu = 0;
     Serial.println(dacOhjausarvo);
	}

//Hiljennä vauhtia eteenpäin
  if (myData.taaksepainKerta == 1 && suuntaEteenpain == true) {
	   eteenpainUusi = eteenpainMuuttuva  - muutosKerta;
     if (eteenpainUusi > 1840 && eteenpainUusi < 3264) {
     dacOhjausarvo = eteenpainUusi;
	   dac.setVoltage(dacOhjausarvo, false);
	   Serial.println(eteenpainUusi);
     eteenpainMuuttuva  = eteenpainPerus;
	   //pysaytaKone = 1840;
     Serial.println("Hidasta kerta");
     eteenpainMuuttuva  = eteenpainUusi;
     suuntaTaaksepain = false;
     suuntaEteenpain = true;
     Serial.println(dacOhjausarvo);
     }
     myData.taaksepainKerta = 0;
	}

//Peruuta kerran
  if (myData.taaksepainKerta == 1 ) {
	   taaksepainUusi = taaksepainMuuttuva - muutosKerta;
     if (taaksepainUusi > 400 && taaksepainUusi < 1840) {
     dacOhjausarvo = taaksepainUusi;
	   dac.setVoltage(dacOhjausarvo, false);
     Serial.println(taaksepainUusi);
	   eteenpainMuuttuva  = eteenpainPerus;
	   //pysaytaKone = 1840;
     Serial.println("Taaksepäin kerta");
     taaksepainMuuttuva = taaksepainUusi;
     suuntaTaaksepain = true;
     suuntaEteenpain = false;
     myData.taaksepainKerta = 0;
     Serial.println(dacOhjausarvo);
     }
	}

  if (myData.taaksepainJatkuvaPainettu == 1) {
	   taaksepainUusi = taysillaTaaksepain;
     dacOhjausarvo = taaksepainUusi;
	   dac.setVoltage(dacOhjausarvo, false);
     Serial.println(taaksepainUusi);
     eteenpainMuuttuva  = eteenpainPerus;
	   //pysaytaKone = 1840;
     Serial.println("Taaksepäin jatkuva painettu");
     suuntaTaaksepain = true;
     suuntaEteenpain = false;
     myData.taaksepainJatkuvaPainettu = 0;
     Serial.println(dacOhjausarvo);
	}

  if (myData.taaksepainJatkuvaVapautettu == 1) {
	   taaksepainUusi = pysaytaKone;
     dacOhjausarvo = taaksepainUusi;
	   dac.setVoltage(dacOhjausarvo, false);
     Serial.println(taaksepainUusi);
     taaksepainMuuttuva = taaksepainPerus;
     eteenpainMuuttuva  = eteenpainPerus;
	   //pysaytaKone = 1840;
     Serial.println("Seis");
     suuntaTaaksepain = false;
     suuntaEteenpain = false;
     myData.taaksepainJatkuvaVapautettu = 0;
     Serial.println(dacOhjausarvo);
	}

  if (myData.seis == 1) {
     dacOhjausarvo = pysaytaKone;
	   dac.setVoltage(dacOhjausarvo, true);
	   eteenpainMuuttuva  = eteenpainPerus;
	   taaksepainMuuttuva = taaksepainPerus;
     myData.seis = 0;
     Serial.println("Kone pysäytetty");
     Serial.println(dacOhjausarvo);
     suuntaEteenpain = false;
     suuntaTaaksepain = false;
	}
  //Serial.println(dacOhjausarvo);

//delay (100);
}