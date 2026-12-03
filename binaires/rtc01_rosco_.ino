
/*
 * ============================================================
 *  RTC-01 ROSCOOS
 *  Interface serie UART <-> I2C
 *
 *  Carte : Arduino Pro Mini 5V / 16 MHz
 *  MCU   : ATmega328P
 *
 *  Liaison rosco_m68k :
 *    115200 bauds, 8 bits, sans parite, 1 stop
 *    Arduino D0 = RX
 *    Arduino D1 = TX
 *
 *  Liaison RTC DS3231 :
 *    A4 = SDA
 *    A5 = SCL
 *
 *  Bibliotheque : Wire.h
 * ============================================================
 */

#include <Wire.h>
#include <string.h>
#include <stdlib.h>

// Adresse I2C du DS3231
#define DS3231_ADDR 0x68

// Registres DS3231
#define REG_SECONDS 0x00
#define REG_STATUS  0x0F
#define REG_TEMP    0x11

// Buffer de reception serie
#define RX_BUFFER_SIZE 48
char rxBuffer[RX_BUFFER_SIZE];
uint8_t rxIndex = 0;

// ------------------------------------------------------------
// Conversion BCD
// ------------------------------------------------------------

uint8_t bcdToDec(uint8_t val)
{
  return ((val >> 4) * 10) + (val & 0x0F);
}

uint8_t decToBcd(uint8_t val)
{
  return ((val / 10) << 4) | (val % 10);
}

// ------------------------------------------------------------
// Communication I2C
// ------------------------------------------------------------

bool readRegister(uint8_t reg, uint8_t &value)
{
  Wire.beginTransmission(DS3231_ADDR);
  Wire.write(reg);

  if (Wire.endTransmission(false) != 0)
    return false;

  if (Wire.requestFrom((uint8_t)DS3231_ADDR, (uint8_t)1) != 1)
    return false;

  value = Wire.read();
  return true;
}

bool writeRegisters(uint8_t firstReg, const uint8_t *data, uint8_t count)
{
  Wire.beginTransmission(DS3231_ADDR);
  Wire.write(firstReg);

  for (uint8_t i = 0; i < count; i++)
    Wire.write(data[i]);

  return (Wire.endTransmission() == 0);
}

// ------------------------------------------------------------
// Lecture de la date et de l'heure
// ------------------------------------------------------------

bool rtcRead(uint16_t &year, uint8_t &month, uint8_t &day,
             uint8_t &hour, uint8_t &minute, uint8_t &second)
{
  Wire.beginTransmission(DS3231_ADDR);
  Wire.write(REG_SECONDS);

  if (Wire.endTransmission(false) != 0)
    return false;

  if (Wire.requestFrom((uint8_t)DS3231_ADDR, (uint8_t)7) != 7)
    return false;

  uint8_t sec  = Wire.read();
  uint8_t min  = Wire.read();
  uint8_t hr   = Wire.read();
  Wire.read();                 // Jour de la semaine
  uint8_t date = Wire.read();
  uint8_t mon  = Wire.read();
  uint8_t yr   = Wire.read();

  second = bcdToDec(sec & 0x7F);
  minute = bcdToDec(min & 0x7F);

  // Heure en mode 24 heures
  if (hr & 0x40)
  {
    uint8_t h = bcdToDec(hr & 0x1F);
    if (hr & 0x20) h += 12;
    if (h == 24) h = 12;
    hour = h;
  }
  else
  {
    hour = bcdToDec(hr & 0x3F);
  }

  day   = bcdToDec(date & 0x3F);
  month = bcdToDec(mon & 0x1F);
  year  = 2000 + bcdToDec(yr);

  return true;
}

// ------------------------------------------------------------
// Verification de la validite de la date
// ------------------------------------------------------------

bool isLeapYear(uint16_t year)
{
  return ((year % 4 == 0 && year % 100 != 0) ||
          (year % 400 == 0));
}

bool validDate(uint16_t year, uint8_t month, uint8_t day,
               uint8_t hour, uint8_t minute, uint8_t second)
{
  if (year < 2000 || year > 2099) return false;
  if (month < 1 || month > 12) return false;
  if (hour > 23 || minute > 59 || second > 59) return false;

  const uint8_t daysInMonth[] =
  {
    31, 28, 31, 30, 31, 30,
    31, 31, 30, 31, 30, 31
  };

  uint8_t maxDay = daysInMonth[month - 1];

  if (month == 2 && isLeapYear(year))
    maxDay = 29;

  return (day >= 1 && day <= maxDay);
}

// ------------------------------------------------------------
// Calcul du jour de la semaine : 1 = dimanche
// ------------------------------------------------------------

uint8_t calculateWeekday(uint16_t year, uint8_t month, uint8_t day)
{
  static const uint8_t offsets[] =
    {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

  if (month < 3)
    year--;

  uint16_t value = year + year / 4 - year / 100 + year / 400
                   + offsets[month - 1] + day;

  return (value % 7) + 1;
}

// ------------------------------------------------------------
// Reglage de la date et de l'heure
// ------------------------------------------------------------

bool rtcSet(uint16_t year, uint8_t month, uint8_t day,
            uint8_t hour, uint8_t minute, uint8_t second)
{
  uint8_t weekday = calculateWeekday(year, month, day);

  uint8_t data[7];

  data[0] = decToBcd(second);
  data[1] = decToBcd(minute);
  data[2] = decToBcd(hour);
  data[3] = decToBcd(weekday);
  data[4] = decToBcd(day);
  data[5] = decToBcd(month);
  data[6] = decToBcd(year - 2000);

  if (!writeRegisters(REG_SECONDS, data, 7))
    return false;

  // Efface le drapeau OSF (oscillateur arrete)
  uint8_t status;

  if (!readRegister(REG_STATUS, status))
    return false;

  status &= ~(1 << 7);

  Wire.beginTransmission(DS3231_ADDR);
  Wire.write(REG_STATUS);
  Wire.write(status);

  return (Wire.endTransmission() == 0);
}

// ------------------------------------------------------------
// Verification du drapeau OSF
// ------------------------------------------------------------

bool rtcLostPower()
{
  uint8_t status;

  if (!readRegister(REG_STATUS, status))
    return true;

  return (status & 0x80) != 0;
}

// ------------------------------------------------------------
// Lecture de la temperature du DS3231
// ------------------------------------------------------------

bool rtcTemperature(float &temperature)
{
  uint8_t msb, lsb;

  if (!readRegister(REG_TEMP, msb))
    return false;

  if (!readRegister(REG_TEMP + 1, lsb))
    return false;

  int8_t integerPart = (int8_t)msb;
  uint8_t fraction = (lsb >> 6) & 0x03;

  temperature = integerPart + (fraction * 0.25);

  return true;
}

// ------------------------------------------------------------
// Analyse d'une commande SET
// Format : SET YYYY-MM-DD HH:MM:SS
// ------------------------------------------------------------

bool parseDateTime(const char *cmd,
                   uint16_t &year, uint8_t &month, uint8_t &day,
                   uint8_t &hour, uint8_t &minute, uint8_t &second)
{
  if (strlen(cmd) != 23)
    return false;

  if (strncmp(cmd, "SET ", 4) != 0)
    return false;

  // Verification des separateurs
  if (cmd[8]  != '-' ||
      cmd[11] != '-' ||
      cmd[14] != ' ' ||
      cmd[17] != ':' ||
      cmd[20] != ':')
    return false;

  // Verification des chiffres
  const uint8_t positions[] =
    {4,5,6,7,9,10,12,13,15,16,18,19,21,22};

  for (uint8_t i = 0; i < sizeof(positions); i++)
  {
    char c = cmd[positions[i]];

    if (c < '0' || c > '9')
      return false;
  }

  year   = (cmd[4]-'0')*1000 + (cmd[5]-'0')*100
         + (cmd[6]-'0')*10 + (cmd[7]-'0');

  month  = (cmd[9]-'0')*10 + (cmd[10]-'0');
  day    = (cmd[12]-'0')*10 + (cmd[13]-'0');
  hour   = (cmd[15]-'0')*10 + (cmd[16]-'0');
  minute = (cmd[18]-'0')*10 + (cmd[19]-'0');
  second = (cmd[21]-'0')*10 + (cmd[22]-'0');

  return validDate(year, month, day, hour, minute, second);
}

// ------------------------------------------------------------
// Traitement des commandes serie
// ------------------------------------------------------------

void processCommand(char *cmd)
{
  uint16_t year;
  uint8_t month, day, hour, minute, second;

  // PING
  if (strcmp(cmd, "PING") == 0)
  {
    uint8_t value;

    if (readRegister(REG_SECONDS, value))
      Serial.println(F("RTC-01 READY"));
    else
      Serial.println(F("ERROR RTC NOT FOUND"));

    return;
  }

  // GET : date et heure completes
  if (strcmp(cmd, "GET") == 0)
  {
    if (!rtcRead(year, month, day, hour, minute, second))
    {
      Serial.println(F("ERROR I2C"));
      return;
    }

    Serial.print(year);
    Serial.print('-');

    if (month < 10) Serial.print('0');
    Serial.print(month);
    Serial.print('-');

    if (day < 10) Serial.print('0');
    Serial.print(day);
    Serial.print(' ');

    if (hour < 10) Serial.print('0');
    Serial.print(hour);
    Serial.print(':');

    if (minute < 10) Serial.print('0');
    Serial.print(minute);
    Serial.print(':');

    if (second < 10) Serial.print('0');
    Serial.println(second);

    return;
  }

  // DATE?
  if (strcmp(cmd, "DATE?") == 0)
  {
    if (!rtcRead(year, month, day, hour, minute, second))
    {
      Serial.println(F("ERROR I2C"));
      return;
    }

    Serial.print(year);
    Serial.print('-');

    if (month < 10) Serial.print('0');
    Serial.print(month);
    Serial.print('-');

    if (day < 10) Serial.print('0');
    Serial.println(day);

    return;
  }

  // TIME?
  if (strcmp(cmd, "TIME?") == 0)
  {
    if (!rtcRead(year, month, day, hour, minute, second))
    {
      Serial.println(F("ERROR I2C"));
      return;
    }

    if (hour < 10) Serial.print('0');
    Serial.print(hour);
    Serial.print(':');

    if (minute < 10) Serial.print('0');
    Serial.print(minute);
    Serial.print(':');

    if (second < 10) Serial.print('0');
    Serial.println(second);

    return;
  }

  // SET YYYY-MM-DD HH:MM:SS
  if (strncmp(cmd, "SET ", 4) == 0)
  {
    if (!parseDateTime(cmd, year, month, day, hour, minute, second))
    {
      Serial.println(F("ERROR INVALID DATE"));
      return;
    }

    if (rtcSet(year, month, day, hour, minute, second))
      Serial.println(F("OK"));
    else
      Serial.println(F("ERROR I2C"));

    return;
  }

  // TEMP?
  if (strcmp(cmd, "TEMP?") == 0)
  {
    float temperature;

    if (!rtcTemperature(temperature))
    {
      Serial.println(F("ERROR I2C"));
      return;
    }

    Serial.print(F("TEMP "));
    Serial.println(temperature, 2);
    return;
  }

  // STATUS?
  if (strcmp(cmd, "STATUS?") == 0)
  {
    uint8_t value;

    if (!readRegister(REG_SECONDS, value))
    {
      Serial.println(F("RTC NOT FOUND"));
      return;
    }

    if (rtcLostPower())
      Serial.println(F("RTC OK CLOCK_NOT_SET"));
    else
      Serial.println(F("RTC OK"));

    return;
  }

  // HELP
  if (strcmp(cmd, "HELP") == 0)
  {
    Serial.println(F("RTC-01 COMMANDS:"));
    Serial.println(F("PING"));
    Serial.println(F("GET"));
    Serial.println(F("DATE?"));
    Serial.println(F("TIME?"));
    Serial.println(F("SET YYYY-MM-DD HH:MM:SS"));
    Serial.println(F("TEMP?"));
    Serial.println(F("STATUS?"));
    Serial.println(F("HELP"));
    return;
  }

  Serial.println(F("ERROR UNKNOWN COMMAND"));
}

// ------------------------------------------------------------
// Initialisation
// ------------------------------------------------------------

void setup()
{
  Serial.begin(115200);

  Wire.begin();
  Wire.setClock(100000);

  rxIndex = 0;

  delay(100);

  Serial.println(F("RTC-01 STARTED"));
}

// ------------------------------------------------------------
// Boucle principale
// ------------------------------------------------------------

void loop()
{
  while (Serial.available() > 0)
  {
    char c = Serial.read();

    // Fin de commande : CR ou LF
    if (c == '\r' || c == '\n')
    {
      if (rxIndex > 0)
      {
        rxBuffer[rxIndex] = '\0';
        processCommand(rxBuffer);
        rxIndex = 0;
      }
    }
    else
    {
      if (rxIndex < RX_BUFFER_SIZE - 1)
      {
        rxBuffer[rxIndex++] = c;
      }
      else
      {
        rxIndex = 0;
        Serial.println(F("ERROR COMMAND TOO LONG"));
      }
    }
  }
}
