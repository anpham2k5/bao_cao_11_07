# Báo cáo tiến độ nghiên cứu ngày 11/07/2026
## A. Công việc đã làm
- Nghiên cứu cảm biến điện dung có cấu tạo 4 tụ
## B. Khó Khăn
## C. Báo cáo chi tiết 
### 1. Cấu tạo phần cứng
- 2 Miếng PCB 1 mặt kích thước 48x48(mm) làm bản GND.
- Mạch PCB ở giữa có cấu tạo của 4 tụ
<div align="center">

![](image/so_do_mach.jpg)

</div>  

- Ở giữa 2 bản tụ là lớp đàn hồi cách điện.
- Cấu trúc cảm biến

<p align="center">
  <img src="image/cau_truc_cam_bien.jpg" width="45%">
  <img src="image/cam_bien_2.jpg" width="45%">
</p>

### 2. Sơ đồ nguyên lí

<div align="center">

![](image/sodonguyenly.jpg)

</div>  

- 4 chân đo ADC là A1, A2, A3, A4.
- Lớp đàn hồi giữa dày 8mm. 
### 3. Kích thước dự tính
- Lắp cảm biến vào ngón tay của bàn tay:
<div align="center">

![](image/ban_tay.jpg)

</div>  

### 4. Code 
#### Sửa hàm trong thư viện
- Hàm lấy trung bình nhiều mẫu thô
```cpp
float ADCTouchSensor::readRaw(unsigned samples) {
    if (!valid)
        return -10000;
    float total = 0.0;
    for (unsigned i=0; i<samples; i++) {
        pinMode(touchDigitalPin, INPUT_PULLUP);
        if (groundedPin >= 0) {
            groundPortable();
        }
#if defined(ADCTOUCH_STM32_GROUND_CHANNEL)
        else {
            ground();
        }
#endif        
        pinMode(touchDigitalPin, INPUT_ANALOG);
        total += analogRead(touchPin);
    }
    return total / ADCTOUCH_DIVIDER / samples;
}
```
thành 2 hàm : 1 hàm lấy 1 mẫu thô và 1 hàm lấy trung bình để khi lấy 1 mẫu trả giá trị int để tối ưu thời gian đo.
```cpp
int ADCTouchSensor::readRaw1() {
    if (!valid)
        return -10000; 

    pinMode(touchDigitalPin, INPUT_PULLUP);
    
    if (groundedPin >= 0) {
        groundPortable();
    }
#if defined(ADCTOUCH_STM32_GROUND_CHANNEL)
    else {
        ground();
    }
#endif        
    
    pinMode(touchDigitalPin, INPUT_ANALOG);
    return analogRead(touchPin);
}
float ADCTouchSensor::readRaw(unsigned samples) {
    if (!valid || samples == 0)
        return -10000;

    long total = 0; 
    
    for (unsigned i = 0; i < samples; i++) {
        int Value1 = readRaw1();
        
        if (Value1 == -10000) {
            return -10000;
        }
        
        total += Value1;
    }
    return (float)total / ADCTOUCH_DIVIDER / samples;
}
```
#### Code đo 4 tụ:

```cpp
#include <Arduino.h>
#include "ADCTouchSensor.h"

void inThangCot(float v1, float v2, float v3, float v4);

ADCTouchSensor pressure1(PA0, PA4, 150);
ADCTouchSensor pressure2(PA1, PA5, 150);
ADCTouchSensor pressure3(PA2, PA6, 150);
ADCTouchSensor pressure4(PA3, PA7, 150);

float Ref1 = 0, Ref2 = 0, Ref3 = 0, Ref4 = 0;
const unsigned int SAMPLES = 100; 
unsigned int time1=0, time2=0, time3=0, time4 =0, Time=0;

void setup() {
  Serial.begin(115200);           
  delay(2000); 

  analogReadResolution(12);       
  
  long totalRaw1 = 0, totalRaw2 = 0, totalRaw3 = 0, totalRaw4 = 0;
  for (unsigned int i = 0; i < SAMPLES; i++) {
    totalRaw1 += pressure1.readRaw1();
    totalRaw2 += pressure2.readRaw1();
    totalRaw3 += pressure3.readRaw1();
    totalRaw4 += pressure4.readRaw1();
    delayMicroseconds(100);
  }
  Ref1 = (float)totalRaw1 / SAMPLES;
  Ref2 = (float)totalRaw2 / SAMPLES;
  Ref3 = (float)totalRaw3 / SAMPLES;
  Ref4 = (float)totalRaw4 / SAMPLES;

}

void loop() {
  unsigned int startTime = micros();

  long totalRaw1 = 0, totalRaw2 = 0, totalRaw3 = 0, totalRaw4 = 0;

  for (unsigned int i = 0; i < SAMPLES; i++) {
    unsigned int st1= micros();
    totalRaw1 += pressure1.readRaw1();
    unsigned int et1=micros();
    unsigned int st2= micros();
    totalRaw2 += pressure2.readRaw1();
    unsigned int et2= micros();
    unsigned int st3= micros();
    totalRaw3 += pressure3.readRaw1();
    unsigned int et3= micros();
    unsigned int st4= micros();
    totalRaw4 += pressure4.readRaw1();
    unsigned int et4= micros();
    // Đo thời gian mỗi phần trong vòng for.
    time1=et1-st1;
    time2=et2-st2;
    time3=et3-st3;
    time4=et4-st4;
  }

  float raw1 = (float)totalRaw1 / SAMPLES;
  float raw2 = (float)totalRaw2 / SAMPLES;
  float raw3 = (float)totalRaw3 / SAMPLES;
  float raw4 = (float)totalRaw4 / SAMPLES;
  
  float value1 = raw1 - Ref1;
  float value2 = raw2 - Ref2;
  float value3 = raw3 - Ref3;
  float value4 = raw4 - Ref4;

  unsigned int Endtime = micros();
  Time = Endtime-startTime;
  
  Serial.print(time1);
  Serial.print("       ");
  Serial.print(time2);
  Serial.print("       ");
  Serial.print(time3);
  Serial.print("       ");
  Serial.println(time4);
  Serial.println(Time);
  inThangCot(value1, value2, value3, value4);
  
  delay(1000); 
}

void inThangCot(float v1, float v2, float v3, float v4) {
  char s1[12], s2[12], s3[12], s4[12];
  char buffer[60];
  dtostrf(v1, 8, 2, s1);
  dtostrf(v2, 8, 2, s2);
  dtostrf(v3, 8, 2, s3);
  dtostrf(v4, 8, 2, s4);
  snprintf(buffer, sizeof(buffer), "%s    %s    %s    %s", s1, s2, s3, s4);
  Serial.println(buffer); 
}
```

### 5. Thử nghiệm độ chống nhiễu của phần cứng
#### Khi đặt nằm ngang:
- Hình ảnh
<div align="center">

![](image/ngang1.jpg)

</div>

#### Khi cho tay vào gần nằm ngang
- Hình ảnh
<div align="center">

![](image/ngang2.jpg)

</div>

#### So sánh

| Khi nằm ngang | Khi cho tay vào gần |
| :--- | :--- |
| <pre>-2.13       -1.34       -0.48       -0.45<br>-2.06       -1.72       -0.55       -0.74<br>-1.88       -1.32       -0.15       -0.41<br>-2.26       -1.37       -0.23       -0.04<br>-3.28       -2.21       -1.37       -1.54<br>-2.77       -2.46       -1.11       -1.23<br>-3.00       -2.25       -1.32       -1.29<br>-3.03       -2.53       -1.21       -1.34<br>-3.20       -3.00       -1.80       -1.42<br>-3.38       -3.20       -1.83       -1.80</pre> | <pre>-3.44       -3.00       -1.68       -1.86<br>-2.92       -2.43       -1.03       -1.79<br>-3.38       -2.98       -1.80       -1.80<br>-3.08       -2.92       -1.69       -1.86<br>-2.64       -2.07       -1.21       -1.33<br>-1.67       -1.81       -1.01       -0.60<br>-1.53       -1.52       -0.59       -0.85<br>-1.81       -2.04       -0.68       -1.06<br>-2.52       -2.36       -0.86       -0.87<br>-2.52       -2.54       -1.23       -1.50</pre> |

=> Số liệu hầu như không thay đổi
#### Khi đặt nằm dọc:
- Hình ảnh
<div align="center">

![](image/doc1.jpg)

</div>

#### Khi cho tay vào gần
- Hình ảnh
<div align="center">

![](image/doc2.jpg)

</div>

#### So sánh

| Khi nằm dọc | Khi cho tay vào gần |
| :--- | :--- |
| <pre>-2.57       -1.51       -0.46        0.61<br>-2.50       -1.23       -0.54       -0.25<br>-2.54       -1.55       -0.58       -0.01<br>-2.82       -1.71       -0.57       -0.17<br>-1.92       -1.42       -0.08        0.08<br>-2.57       -1.47       -0.14        0.00<br>-2.25       -1.50       -0.69        0.06<br>-2.47       -1.86       -0.09       -0.24<br>-3.11       -1.87       -0.37       -0.08<br>-2.85       -1.69       -0.23       -0.21</pre> | <pre>-2.99       -2.86        0.98       -0.15<br>-2.58       -2.50        1.76        0.29<br>-2.55       -2.40        1.80        0.15<br>-2.51       -2.52        1.85        0.78<br>-3.02       -2.23        2.26        1.23<br>-3.46       -2.79        1.93        1.05<br>-2.98       -2.69        2.09        0.41<br>-2.73       -1.82        2.10        0.83<br>-2.74       -2.35        2.32        0.69<br>-2.58       -2.28        2.70        0.45</pre> |
### 6. Kết quả
#### Thời gian đo
<div align="center">

![](image/thoi_gian.jpg)

</div>

```cpp
Thời gian lấy 1 mẫu tụ 1 là : 300us
Thời gian lấy 1 mẫu tụ 2 là : 305us
Thời gian lấy 1 mẫu tụ 3 là : 308us
Thời gian lấy 1 mẫu tụ 4 là : 308us
=> Tổng thời gian khi đo mỗi tụ 100 mẫu là : 122941us
```

#### Với miếng xốp rửa bát: độ dày 8mm
-Phần cứng cảm biến:
<p align="center">
  <img src="image/mut1.jpg" width="20%">
  <img src="image/mut2.jpg" width="20%">
  <img src="image/mut3.jpg" width="20%">
  <img src="image/mut4.jpg" width="20%">
</p>

```cpp
    0.94        0.98       -0.40       -0.47 //Khi mới bắt đầu
   -1.42       -1.84       -1.77       -1.61
   -1.70       -0.45       -0.08       -0.22
   72.82       90.35       86.66       94.64
   80.45      100.41       97.51      106.08 //Khi tác dụng lực 20N
   84.91      103.31      101.10      108.15
   83.47      103.13      101.01      109.14
   85.25      105.19      103.28      111.41
   87.65      107.93      107.25      114.27
   90.21      105.16      113.81      114.89
   95.49      106.09      118.16      115.11
    8.44       10.59        8.86        9.33 //Sau khi thả không tác động lực 
    4.82        6.00        5.01        5.27 //nhưng chưa về xấp xỉ 0 liền
    1.64        3.11        2.82        3.27
    3.03        4.62        3.20        4.24
    1.99        4.60        3.82        3.83
```
#### Với miếng xốp gói hàng: độ dày 5mm
- Phần cứng cảm biến:
<p align="center">
  <img src="image/xop1.jpg" width="30%">
  <img src="image/xop2.jpg" width="30%">
  <img src="image/xop3.jpg" width="30%">
</p>

```cpp
   -0.69        2.81        4.12        3.38 //Khi không tác động
    0.59        6.42        7.02        7.62
    0.46        3.32        3.58        2.60
   -0.47       -2.98       -1.05        0.35
    0.19       -0.79        1.18        0.83
    1.28        9.22        9.82        7.37
   -0.30        1.72        0.01       -1.14
   -0.20       -2.32       -0.65       -0.67
   -0.74        0.05        0.46        1.96
    0.38        8.23        9.14        8.25
   -0.68       -3.93       -3.35       -3.14
    0.16       -1.41       -0.25       -0.33
   -1.90      -20.08      -18.91      -18.06 //Khi tác động lực 20N
    0.16      -12.52       -9.68      -13.52
   -0.75      -17.18      -15.80      -20.51
   -1.19      -11.84       -8.78      -12.90
    0.78       -1.74       -0.48       -5.04
   -1.08      -15.36      -14.91      -19.98
   -0.42      -10.45       -9.92      -12.79
    1.20       -1.81        0.97       -4.91
   -0.21      -16.40      -14.82      -18.41
   -1.30      -11.48       -9.20      -12.84
    0.49       -1.09       -0.86       -1.65 // Sau khi bỏ tác động lực
   -2.06        0.75        3.86        3.37
   -1.99        2.25        5.72        5.78

```
#### Với băng dính xốp: độ dày 2mm
- Phần cứng cảm biến:
<p align="center">
  <img src="image/bang1.jpg" width="30%">
  <img src="image/bang2.jpg" width="30%">
  <img src="image/bang3.jpg" width="30%">
</p>

```cpp
    1.23        0.51        0.23        0.87 // Khi không có tác động
    1.73        2.13        1.79        1.58
    5.46        4.18        3.69        2.07
    2.41        0.62       -0.45       -1.13
    2.92        2.27        1.22        0.36
    6.44        7.54        8.06        6.47 // Khi tác động lực 20N
    5.16        6.04        7.19        4.62
    6.68        6.91        7.97        4.91
    9.10        8.97       11.20        8.15
    8.17        7.01        8.07        4.42
    6.66        6.77        7.91        5.16
    7.04        7.11        8.96        6.33
   10.99       14.31       15.44        9.33 // Khi tác động lực 30N
    8.59        9.96       11.64        5.96
    7.01       10.84       12.30        6.52
    8.27       11.84       14.26        8.11
   10.37       12.30       13.89        6.60
    7.12       10.47       12.75        6.22
    7.66       11.19       13.10        6.26
   11.21       14.45       16.08        7.13

```
### 7. So sánh chung chân xả và khác chân

<p align="center">
  <img src="image/chung1.jpg" width="45%">
  <img src="image/rieng1.jpg" width="45%">
</p>

<p align="center">
  <img src="image/chung.jpg" width="45%">
  <img src="image/rieng.jpg" width="45%">
</p>
