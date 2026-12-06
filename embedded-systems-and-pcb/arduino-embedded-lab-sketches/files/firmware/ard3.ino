// تحديد طرف التوصيل
const int pwmPin = 18; 

// إعدادات الـ PWM المطلوبة
const int pwmFreq = 25000;    // التردد: 25kHz
const int pwmResolution = 10;  // الدقة: 10 بت (تعطينا مدى من 0 إلى 1023)

// حساب دورة العمل (58.3% من 1023)
// 1023 * 0.583 = 596.4
const int dutyCycleValue = 596; 

void setup() {
  // تهيئة الطرف كـ PWM بالتردد والدقة المطلوبة مباشرة
  // هذه الدالة في الإصدارات الحديثة تغني عن ledcSetup و ledcAttachPin
  ledcAttach(pwmPin, pwmFreq, pwmResolution);
  
  // تشغيل إشارة الـ PWM بقيمة دورة العمل المحسوبة
  ledcWrite(pwmPin, dutyCycleValue);
}

void loop() {
  // وحدة الـ LEDC في ESP32-S3 ستستمر بتوليد الإشارة 
  // بشكل مستقل تماماً عن المعالج (Hardware PWM).
}
