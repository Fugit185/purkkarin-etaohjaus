# Purkkarin etäohjaus

ESP32-pohjainen kauko-ohjain purjeveneen sähkömoottorin ohjaukseen ESP-NOW -protokollaa käyttäen.

## Rakenne

```
purjeveneenKaukoohjain/
├── lahettava_osapuoli/
│   └── lahettava_osapuoli.ino   # Kauko-ohjaimen koodi (3 nappia)
└── vastaanotin/
    └── vastaanotin.ino          # Vastaanottimen koodi (DAC-ohjaus)
```

## Toimintaperiaate

### Lähettävä osapuoli (kauko-ohjain)
- 3 painonappia: **Eteenpäin** (pin 25), **Seis** (pin 26), **Taaksepäin** (pin 27)
- Lyhyt painallus = yksi askel
- Pitkä painallus = täysi ohjaus
- Lähettää komennot ESP-NOW:lla vastaanottimelle

### Vastaanotin
- Vastaanottaa ESP-NOW -paketit ja ohjaa moottoria MCP4725 DAC:n kautta
- DAC muuntaa numeroarvon jännitteeksi (0–5 V)
- **Seis = 2,25 V** (DAC-arvo 1843)
- **Täysi eteenpäin = 4 V** (DAC-arvo 3277)
- **Täysi taaksepäin = 0,5 V** (DAC-arvo 410)

## Kytkennät

### Lähettävä osapuoli (ESP32)
| Nappi | Pin |
|---|---|
| Eteenpäin | GPIO 25 |
| Seis | GPIO 26 |
| Taaksepäin | GPIO 27 |

Napit kytketään GND:hen, sisäinen pull-up käytössä (`INPUT_PULLUP`).

### Vastaanotin (ESP32)
| Komponentti | Yhteys |
|---|---|
| MCP4725 DAC | I2C: SDA = GPIO 21, SCL = GPIO 22 |
| DAC I2C-osoite | 0x62 |

## Asennus

1. Asenna Arduino IDE ja ESP32-tuki
2. Asenna kirjastot:
   - `Adafruit MCP4725`
3. Päivitä vastaanottimen MAC-osoite lähettävään koodiin:
   ```cpp
   uint8_t broadcastAddress1[] = {0xXX, 0xXX, 0xXX, 0xXX, 0xXX, 0xXX};
   ```
4. Käännä ja lataa `lahettava_osapuoli.ino` lähettävään ESP32:een
5. Käännä ja lataa `vastaanotin.ino` vastaanottavaan ESP32:een

## Viestipaketti

```cpp
typedef struct koonti_paketti {
  int eteenpainKerta;             // Lyhyt painallus eteenpäin
  int eteenpainJatkuvaPainettu;   // Pitkä painallus eteenpäin (pohjassa)
  int eteenpainJatkuvaVapautettu; // Pitkä painallus eteenpäin (vapautettu)
  int seis;                       // Pysäytys
  int taaksepainKerta;            // Lyhyt painallus taaksepäin
  int taaksepainJatkuvaPainettu;  // Pitkä painallus taaksepäin (pohjassa)
  int taaksepainJatkuvaVapautettu;// Pitkä painallus taaksepäin (vapautettu)
} koonti_paketti;
```

## Lisenssi

Perustuu Rui Santosin ESP-NOW esimerkkikoodiin (RandomNerdTutorials.com).
