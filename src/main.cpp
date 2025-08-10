#include <Arduino.h>
#include <ESP32Servo.h>
#include <Bluepad32.h>

ControllerPtr controller;
Servo myServo;
Servo myMotor;

void onConnectedController(ControllerPtr ctl) {
  controller = ctl;
  Serial.println("Controller connected!");
  
  ctl->setColorLED(0, 64, 0);
  ctl->setRumble(0 , 120 );
  delay(200);
  ctl->setRumble(0, 0);
}

void onDisconnectedController(ControllerPtr ctl) {
  if (controller == ctl) controller = nullptr;
  Serial.println("Controller disconnected.");
}

void printGamepad(ControllerPtr gp) 
{
  if (!gp || !gp->isConnected()) return;

  int lx = gp->axisX();
  int ly = gp->axisY();
  int rx = gp->axisRX();
  int ry = gp->axisRY();

  int lt = gp->brake();  
  int rt = gp->throttle(); 

  bool a = gp->a();
  bool b = gp->b();
  bool x = gp->x();
  bool y = gp->y();
  bool lb = gp->l1();
  bool rb = gp->r1();
  bool back = gp->miscBack();
  bool start = gp->miscStart();

  static uint32_t lastPrint = 0;
  uint32_t now = millis();
  
  if (now - lastPrint > 100) 
  {
    lastPrint = now;
    Serial.printf("LX:%4d LY:%4d  RX:%4d RY:%4d  LT:%4d RT:%4d  "
                  "A:%d B:%d X:%d Y:%d LB:%d RB:%d Back:%d Start:%d\n",
                  lx, ly, rx, ry, lt, rt, a, b, x, y, lb, rb, back, start);
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  ledcSetup(0, 50, 16);
  ledcAttachPin(13, 0);
  ledcSetup(1, 50, 16);
  ledcAttachPin(14, 1);

  BP32.setup(&onConnectedController, &onDisconnectedController);
  myServo.attach(13);
  myMotor.attach(14);
  myServo.write(60);
  myMotor.write(90);

  Serial.println("Put your Xbox controller in pairing mode and wait...");
  delay(2000);
}

void loop() {
  BP32.update();
  float trim = trim + controller->r1() / 300.0 - controller->l1() / 300.0;
  int steer = pow((controller->axisX() / 512.0), 3) * 45 + 60;
  int speed = (controller->throttle() / 1024.0) * 90 - (controller->brake() / 1024.0) * 90 + 90;

  if (controller) {
    myServo.write(steer + trim);
    myMotor.write(speed);

    printGamepad(controller);
  }
  else {
    Serial.println("No Controller Connected");
    myMotor.write(90);
    delay(980);
  }
  delay(20);
}
