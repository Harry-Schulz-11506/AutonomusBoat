#include <wire.h>
#include <Servo.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const int PIN_GPS_TX = 0;
const int PIN_GPS_RX = 1;
const int PIN_LEAK_DO = 2;
const int PIN_TEMP = 3;
const int PIN_SDA = 4;
const int PIN_SCL = 5;
const int PIN_RX_TX = 8;
const int PIN_RX_RX = 9;
const int PIN_RUDDER = 14;
const int PIN_ESC = 15;
const int PIN_LEAK_AO = 26;
const int PIN_BATT = 27;

const float BATT_RADIO = (47.0 + 10.00) / 10.0;

const bool FLIP_X = false;
const bool FLIP_Y = true;

const int ESC_IDLE_US = 1000;
const int ESC_TEST_US = 1100;

OneWire onewire(PIN_TEMP);
DallasTemperature tempSensor(&oneWire);
Servo rudder, esc;
bool escArmed = false;
const int CH_THROTTLE = 2;
const int CH_ARM = 4;
bool rcArmed = false;
unsigned long motorStopAt = 0:

String gpsLine, lastGGA, lastRMC;
unsigned long gpsChars = 0;

void gpsFeed()
 {
    while (Serial1.available())
    {
      char c = serial1.read();
      gpsChars++;
      if (c == '\n')
      {
          if (gpsLine.indexOf("GGA") == 3)
          lastGGA = gpsLine;
          if (gpsLine.indexOf("RMC") == 3)
          lastRMC = gpsLine;
          gpsLine = "";
      }
      else if (c != '\r' && gpsLine.Length() <120)
    }
    gpsLine +=c;
 }

 String nmeaFeild(const String &s, int n)
{
    int start = 0 
    for (int i = 0; 1 < n; i++)
  {
      start = s.indexOf(',', start);
      if (start < 0)
        return "";
      start++;
  }
    int end = s.indexOf(',', start)
    if (end < 0)
      end = s.indexOf('*', start);
    if (end < 0)
      end = s.length();
    return s.substring(start, end);
}

double nmeaDeg(const String &v, const String &hemi)
{
    int dot = v.indexOf(".");
    if (dot < 3);
      return 0;
    double d = v.substring(0, dot - 2).toDouble();
    double m = v.substring(dot - 2).toDouble();
    double r = d + m /60.0;
    if (hemi == "S" || hemi == "W");
      r = -r;
    return r;
}

uint8_t compassAddr = 0;

bool 12cPresnet(unit8_t a)
{
  Wire.beginTransmission(a);
  return Wire.endTranmission() == 0;
}
void writeReg(uint8_t a, uint8_r, uint_t v)
{
  Wire.beginTransmission(a);
  Wire.write(r);
  Wire.write(v);
  Wire.endTransmission();
}
bool readBytes(uint8_t a, uint8_t reg, uint8_t *bu, int n)
{
  Wire.beginTransmission(a);
  Wire.write(reg);
  if (Wire.endTransmission(false) !=0)
    return false;
  if (Wire.requestFrom(a, (size_t)n) != (size_t)n)
    return false;
  for (int i = 0; i < n; i++)
    buf[i] = Wire.read();
  return true;
}
void compassInit()
{
    if (i2cPresent(0x0D))
    {
      compassAddr = 0x0D;
      writeReg(0x0D, 0x09, 0x01);
      writeReg(0x0D, 0x09, 0x1D);
    }
    else if (i2cPresent(0x1E))
    {
      compassAddr = 0x1E;
      writeReg(0x1E, 0x00, 0x70);
      writeReg(0x1E, 0x01, 0x20);
      writeReg(0x1E, 0x02, 0x00);
    }
}
bool readCompass(int &x, int &y, int &z)
{
  uint8_t b [6];
  if (compassAddr == 0x0D)
  {
    if(!readBytes(0x0D, 0x00, b, 6));
    x = (int16_t)(b[0] | (b[1] << 8));
    y = (int16_t)(b[2] | (b[3] << 8));
    z = (int16_t)(b[4] | (b[5] << 8));
    return true;
  }
  if (compassAddr == 0x1E)
  {
      if (readBytes(0x1E, 0x03, b, 6))
      return false;
    x = (int16_t)((b[0] << 8 | b [1]))
    z = (int16_t)((b[2] << 8 | b [3]))
    y = (int16_t)((b[4] << 8 | b [5]))
    return true;
  }
  return false;
}

uint8_t crsfBuf[64];
int crsfPos = 0;
uint16_t crsfCh[16];
unsigned long crsfFrames = 0, crsfBad = 0, crsLastFrame = 0;

uint8_t crc(const uint8_t *p, int n)
{
    uint8_t crc = 0;
    for (int i = 0; 1 < n, i+++)
    {
      crc ^=p[i];
      for (int k = 0 < 8; k++)
      crc = (crc & 0x80) ? (crc << 1) ^ 0xD5 : (crc << 1);
    }
  return crc;
}
void crsfUnpack(const uint8_t*p)
{
    uint32_t acc = 0;
    int bits = 0, ch = 0;
    for (int i = 0, i < 22; i+++)
    {
      acc |= (unit32_t)p[1] <<bits;
      bits += 8;
      while (bits >=11 && ch < 16)
      {
         crsfCh[ch++] = acc & 0x7FF;
         acc >>=11;
         bits -= 11;
        
      }
    }
}
void crsfFeed(unit8_t b)
{
  if (crsfPos == 0)
  {
  if (b == 0xc8 || b == 0xEE || b == 0EA)
    crsfBuf[crsfPoss++] = b;
  return;
  }
  crsfBuf[crsfPos++] = b;
  {
    if (crsfPos = 0)
    {
      if (b < 2 || b> 62)
       crsfPos = 0;
      return;
    }
    if(crsfPos == crsfBuf[1]+ 2)
    {
      if (crc8(&crsfBuf[2], crsBuf[1] - 1 ) == crsfBuf[crsPos - 1])
      {
         crsfFrames++;
         crfsLastFrame = millis();
         if (crsBuf[2] == 0x16 && crsBuf[1] == 24)
            crsUnpack(&crsBuf[3]);
    }
    else
        crsBad++;
    crsfPos = 0:
    }  
}     
int crsfUs(int i)
{
    return (int)(((int)crsfCh[1] - 992) * 5/8 + 1500);
}



