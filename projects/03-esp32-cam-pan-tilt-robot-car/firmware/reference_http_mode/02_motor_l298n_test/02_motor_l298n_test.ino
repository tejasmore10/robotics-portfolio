//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> 02 ESP32 CAM Test DC Motor and Driver L298N
/* ======================================== GPIO for controlling dc motors. */
// For more details, please see the installation picture.
#define Motor_R_Dir_Pin   2
#define Motor_R_PWM_Pin   3
#define Motor_L_Dir_Pin   13
#define Motor_L_PWM_Pin   12
/* ======================================== */

/* ======================================== Variables declaration */
// setting PWM properties
const int PWM_Freq = 5000;
const int PWM_Resolution = 8;
const int PWM_Channel_Mtr_R = 5;
const int PWM_Channel_Mtr_L = 6;
/* ======================================== */

/* ________________________________________________________________________________ VOID SETUP */
void setup() {
  // put your setup code here, to run once:
  /* ---------------------------------------- The pin to set the direction of rotation of the motor is set as OUTPUT. */
  pinMode(Motor_R_Dir_Pin, OUTPUT);
  pinMode(Motor_L_Dir_Pin, OUTPUT);
  /* ---------------------------------------- */
  
  ledcAttachPin(Motor_R_PWM_Pin, PWM_Channel_Mtr_R);
  ledcAttachPin(Motor_L_PWM_Pin, PWM_Channel_Mtr_L);
  ledcSetup(PWM_Channel_Mtr_R, PWM_Freq, PWM_Resolution);
  ledcSetup(PWM_Channel_Mtr_L, PWM_Freq, PWM_Resolution);

  delay(500);
}
/* ________________________________________________________________________________ */

/* ________________________________________________________________________________ VOID LOOP */
void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(Motor_R_Dir_Pin, HIGH);
  ledcWrite(PWM_Channel_Mtr_R, 180);
  digitalWrite(Motor_L_Dir_Pin, HIGH);
  ledcWrite(PWM_Channel_Mtr_L, 180);
  delay(1000);

//  Move_Forward(150);
//  delay(5000);
//  Move_Backward(150);
//  delay(5000);
//  Move_Right(150);
//  delay(5000);
//  Move_Left(150);
//  delay(5000);
//  Move_Stop();
//  delay(2000);
}
/* ________________________________________________________________________________ */

/* ________________________________________________________________________________ */
void Move_Forward(int pwm_val) {
  int pwm_result = 255 - pwm_val;
  digitalWrite(Motor_R_Dir_Pin, HIGH);
  ledcWrite(PWM_Channel_Mtr_R, pwm_result);
  digitalWrite(Motor_L_Dir_Pin, HIGH);
  ledcWrite(PWM_Channel_Mtr_L, pwm_result);
}
/* ________________________________________________________________________________ */

/* ________________________________________________________________________________ */
void Move_Backward(int pwm_val) {
  digitalWrite(Motor_R_Dir_Pin, LOW);
  ledcWrite(PWM_Channel_Mtr_R, pwm_val);
  digitalWrite(Motor_L_Dir_Pin, LOW);
  ledcWrite(PWM_Channel_Mtr_L, pwm_val);
}
/* ________________________________________________________________________________ */

/* ________________________________________________________________________________ */
void Move_Right(int pwm_val) {
  int pwm_result = 255 - pwm_val;
  digitalWrite(Motor_R_Dir_Pin, LOW);
  ledcWrite(PWM_Channel_Mtr_R, pwm_val);
  digitalWrite(Motor_L_Dir_Pin, HIGH);
  ledcWrite(PWM_Channel_Mtr_L, pwm_result);
}
/* ________________________________________________________________________________ */

/* ________________________________________________________________________________ */
void Move_Left(int pwm_val) {
  int pwm_result = 255 - pwm_val;
  digitalWrite(Motor_R_Dir_Pin, HIGH);
  ledcWrite(PWM_Channel_Mtr_R, pwm_result);
  digitalWrite(Motor_L_Dir_Pin, LOW);
  ledcWrite(PWM_Channel_Mtr_L, pwm_val);
}
/* ________________________________________________________________________________ */

/* ________________________________________________________________________________ */
void Move_Stop() {
  digitalWrite(Motor_R_Dir_Pin, LOW);
  ledcWrite(PWM_Channel_Mtr_R, 0);
  digitalWrite(Motor_L_Dir_Pin, LOW);
  ledcWrite(PWM_Channel_Mtr_L, 0);
}
/* ________________________________________________________________________________ */
//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
